"""
Name:        check_build.py
Description: what a compiler and a linker would say of the build (CMakeLists.txt), on a computer that has none: that its
             files are there and each .c is in some target; each file of C read whole, headers and all, with its types, its
             constraints and its flow (tools/core/c_reader); and each program linked: what is asked for and not there, what
             is there twice, what nobody asks for. What stops a build comes first, then what GCC (-Wall -Wextra) and MSVC
             (/W4) warn of. The C++ of the reference tools is not read: only what it asks the runtime for, by its names.
             It is a reading of C11, and no compiler.
             What it does not see: what only the optimizer finds, the system's own headers and SDL's (c_reader/headers has
             stand-ins of them, written by hand), CMake itself, and what the program does.
             Usage: python tools/check_build.py [--src DIR] [--sound DIR] [--timed DIR] [--generated DIR]
                    [--for NAMES] [--only TEXT] [--all] [--quiet KINDS]
                    python tools/check_build.py --faults [--for NAMES]    (the reader itself, with a fault of each kind)
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos
"""
import argparse
import re
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
ROOT = TOOLS.parent
sys.path[:0] = [str(TOOLS / "core")]

from c_reader import faults, names  # noqa: E402
from c_reader.c11 import Reader, Stop, Unit  # noqa: E402
from c_reader.cmake import Cmake  # noqa: E402
from c_reader.cpp import Preprocessor, Source, Tok  # noqa: E402
from c_reader.flow import Flow  # noqa: E402
from c_reader.types import Model, show  # noqa: E402

MODELS = {"linux": Model("linux", 8, 8), "windows": Model("windows", 4, 8, msvc=True), "mingw": Model("mingw", 4, 8),
          "big": Model("big", 8, 8, big=True), "32": Model("32", 4, 4)}

# kind: (how bad, what says it). 1 stops the build in some compiler; 2 GCC's -Wall or MSVC's /W3 (or with no option);
# 3 -Wextra or /W4; 4 only if it is asked for by its name
KINDS = {
    "syntax": (1, "every compiler"), "undeclared": (1, "every compiler"), "implicit-function": (1, "C99"),
    "implicit-int": (1, "C99"), "redefinition": (1, "every compiler"), "conflicting-types": (1, "every compiler"),
    "no-member": (1, "every compiler"), "call-count": (1, "every compiler"), "int-conversion": (1, "GCC 14, Clang 15"),
    "incompatible-pointer": (1, "GCC 14, Clang 16"), "incompatible": (1, "every compiler"), "assign-const": (1, "every compiler"),
    "not-lvalue": (1, "every compiler"), "void-value": (1, "every compiler"), "incomplete": (1, "every compiler"),
    "static-assert": (1, "every compiler"), "duplicate-case": (1, "every compiler"), "label-declaration": (1, "before C23"),
    "label-end": (1, "before C23"), "undefined-label": (1, "every compiler"), "not-constant": (1, "every compiler"),
    "vla": (1, "MSVC C2057"), "extension": (1, "MSVC"), "missing-include": (1, "every compiler"),
    "hash-error": (1, "every compiler"), "init-excess": (1, "MSVC C2078; GCC warns"), "return-value": (1, "GCC 14"),
    "inline-linkage": (1, "the linker"), "msvc-nesting": (1, "MSVC C1061"), "msvc-string": (1, "MSVC C2026"),
    "link-missing": (1, "the linker"), "link-twice": (1, "the linker"), "library-name": (1, "GCC, the linker"),
    "macro-name": (1, "MSVC's or GCC's headers"), "missing-file": (1, "CMake"),
    "discarded-qualifiers": (2, "GCC; MSVC C4090"), "overflow": (2, "GCC -Woverflow; MSVC C4305"),
    "shift-count": (2, "GCC; MSVC C4293"), "div-by-zero": (2, "GCC; MSVC C2124"), "macro-redefined": (2, "GCC; MSVC C4005"),
    "distinct-pointers": (2, "GCC; MSVC C4133"), "pointer-integer": (2, "GCC; MSVC C4047"), "pointer-sign": (2, "-Wpointer-sign"),
    "int-to-pointer": (2, "GCC; MSVC C4312"), "pointer-to-int": (2, "GCC; MSVC C4311"), "null-read": (2, "-Wnull-dereference"),
    "return-type": (2, "-Wreturn-type; MSVC C4715, C4716"), "uninit": (2, "-Wuninitialized; MSVC C4700"),
    "maybe-uninit": (2, "-Wmaybe-uninitialized; MSVC C4701"), "unused-variable": (2, "-Wunused-variable; MSVC C4101"),
    "unused-but-set": (2, "-Wunused-but-set-variable"), "unused-function": (2, "-Wunused-function"),
    "unused-label": (2, "-Wunused-label; MSVC C4102"), "unused-value": (2, "-Wunused-value"),
    "unused-result": (2, "glibc, -Wunused-result"), "parentheses": (2, "-Wparentheses"),
    "dangling-else": (2, "-Wdangling-else"), "logical-not": (2, "-Wlogical-not-parentheses"), "format": (2, "-Wformat"),
    "address": (2, "-Waddress"), "sequence": (2, "-Wsequence-point"), "char-subscripts": (2, "-Wchar-subscripts"),
    "switch-enum": (2, "-Wswitch"), "bool-operation": (2, "-Wbool-operation"), "int-in-bool": (2, "-Wint-in-bool-context"),
    "missing-braces": (2, "-Wmissing-braces"), "return-local": (2, "GCC; MSVC C4172"), "array-bounds": (2, "-Warray-bounds"),
    "noreturn-returns": (2, "GCC; MSVC C4646"), "unknown-pragma": (2, "-Wunknown-pragmas"), "extern-init": (2, "GCC"),
    "scoped-struct": (2, "GCC"), "scalar-braces": (2, "GCC"), "case-range": (2, "GCC; MSVC C4809"),
    "extra-tokens": (2, "GCC; MSVC C4067"), "switch-bool": (2, "GCC"), "pointer-arith": (1, "MSVC C2036"),
    "unterminated": (2, "GCC 15"), "packed-address": (2, "-Waddress-of-packed-member"), "comment": (2, "-Wcomment"),
    "sign-order": (2, "MSVC C4018; -Wextra's -Wsign-compare"), "msvc-minus": (2, "MSVC C4146"),
    "msvc-narrow": (2, "MSVC C4244, C4267"), "msvc-truncated": (2, "MSVC C4305, C4309"),
    "sign-compare": (3, "-Wsign-compare; MSVC C4389"), "unused-parameter": (3, "-Wunused-parameter; MSVC C4100"),
    "unused-but-set-parameter": (3, "-Wunused-but-set-parameter"), "type-limits": (3, "-Wtype-limits; MSVC C4296"),
    "fallthrough": (3, "-Wimplicit-fallthrough"), "missing-field": (3, "-Wmissing-field-initializers"),
    "override-init": (3, "-Woverride-init"), "empty-body": (3, "-Wempty-body"), "old-declaration": (3, "-Wold-style-declaration"),
    "cast-function-type": (3, "-Wcast-function-type"), "narrow": (3, "MSVC C4244 at /W4"),
    "unreachable": (3, "MSVC C4702"), "strict-prototypes": (4, "-Wstrict-prototypes"),
    "missing-prototypes": (4, "-Wmissing-prototypes"), "cast-qual": (4, "-Wcast-qual"), "cast-align": (4, "-Wcast-align"),
    "shadow": (4, "-Wshadow"), "nested-extern": (4, "-Wnested-externs"), "pedantic": (4, "-Wpedantic"), "undef": (4, "-Wundef"),
    "format-security": (4, "-Wformat-security"), "unasked": (4, "nothing: said here"), "note": (4, "nothing: said here"),
}


# what only MSVC says, and what its options leave out
MSVC_ONLY = {"narrow", "msvc-narrow", "msvc-minus", "msvc-truncated"}
LEFT_OUT = {"/wd4244": {"narrow", "msvc-narrow"}, "/wd4146": {"msvc-minus"}, "/wd4102": {"unused-label"},
            "/wd4267": {"msvc-narrow"}, "/wd4018": {"sign-order"}, "/wd4100": {"unused-parameter"}}


class Report:
    def __init__(self, only):
        self.found, self.only = defaultdict(set), only

    def add(self, kind, path, line, what, model):
        name = path.as_posix() if isinstance(path, Path) else str(path)
        self.found[kind, name, line, what].add(model)


def short(path):
    for base, said in PLACES:
        if path.startswith(base):
            return said + path[len(base):]
    return path


PLACES = [(ROOT.as_posix() + "/", "")]


class Compiler:
    """Reads the files of the build for one computer"""

    def __init__(self, model, report):
        self.model, self.report, self.held, self.units, self.tokens, self.functions = model, report, {}, {}, 0, 0
        self.includes, self.left_out = set(), set()

    def said(self, kind, tok, what):
        if tok.file is not None and "c_reader" in str(tok.file.path) or kind in self.left_out or \
                kind in MSVC_ONLY and not self.model.msvc:
            return
        self.report.add(kind, tok.file.path if tok.file is not None else "?", tok.line, what, self.model.name)

    def start(self, include, defines):
        """A preprocessor and a reader with nothing read"""
        cpp = Preprocessor(include, {**self.model.defines(), **defines}, self.said)
        return cpp, Reader(self.model, self.said)

    def header(self, folder, include, defines):
        """What a file whose first line is #include "game.h" starts from: read once"""
        key = folder, tuple(include), tuple(defines.items())
        if key not in self.held:
            cpp, reader = self.start(include, defines)
            first = Source(folder / "(the game's header)", '#include "game.h"\n')
            cpp.run(first)
            unit = Unit(folder / "game.h")
            reader.read(cpp.out, unit)
            self.finish(cpp, reader, unit, None)
            self.held[key] = cpp.macros, reader.scopes[0], reader.tags[0], unit, cpp.includes
        return self.held[key]

    def compile(self, path, include, defines):
        key = path, tuple(include), tuple(defines.items())
        if key in self.units:
            return self.units[key]
        source = Source.of(path)
        first = next((raw for _, raw in source.lines), None)
        if first and first.strip() == '#include "game.h"' and any((folder / "game.h").is_file() for folder in include):
            folder = next(f for f in [path.parent, *include] if (f / "game.h").is_file())
            macros, base, tags, head, included = self.header(folder, include, defines)
            cpp, reader = self.start(include, {})
            cpp.macros = dict(macros)
            below = head
            reader.base, reader.base_tags = base, tags
            open_tags = {name: tag for name, tag in tags.items() if tag.fields is None}
            self.includes |= {i[3] for i in included if i[3]}
        else:
            cpp, reader = self.start(include, defines)
            open_tags, below = {}, None
        cpp.run(source)
        for line, what in source.bad:
            self.report.add("comment" if "comment" in what else "syntax", path, line, what, self.model.name)
        self.includes |= {i[3] for i in cpp.includes if i[3]}
        unit = Unit(path)
        reader.read(cpp.out, unit)
        self.tokens += len(cpp.out)
        self.finish(cpp, reader, unit, path)
        if below is not None:               # (what the header's own functions ask for, where the file calls them)
            whole = Unit(path)
            whole.functions = below.functions + unit.functions
            whole.asks_by = {**below.asks_by, **unit.asks_by, None: {**below.asks_by.get(None, {}), **unit.asks_by.get(None, {})}}
            whole.settle()
            unit.asks = whole.asks
        else:
            unit.settle()
        for tag in open_tags.values():
            tag.fields = tag.by_name = tag.size = None
        self.units[key] = unit
        unit.macros = cpp.macros
        return unit

    def finish(self, cpp, reader, unit, path):
        """What is said once a file is read: its functions' flow, and what it has and does not use"""
        for function in unit.functions:
            Flow(function, lambda kind, tok, what: self.said(kind, tok, what)).run()
        self.functions += len(unit.functions)
        here = {s for s in Source.held.values() if path is not None and s.path == path}
        for sym in reader.scopes[0].values():
            mine = sym.file in here
            if sym.storage == "static" and not sym.used and sym.defined and not sym.inline and (mine or path is None):
                kind = "unused-function" if sym.kind == "func" else "unused-variable"
                self.said(kind, sym.tok, f"{sym.name} is static and not used")
            elif sym.storage == "static" and sym.kind == "func" and not sym.defined and (sym.used or mine):
                self.said("link-missing", sym.tok, f"{sym.name} is static and has no body")
            elif sym.inline and mine and not sym.used and sym.storage == "static":
                self.said("unasked", sym.tok, f"{sym.name} is static inline in a .c and not used")
            if sym.kind in ("func", "var") and sym.storage != "static" and sym.name in names.LIBRARY and \
                    not from_reader(sym.file):
                self.said("library-name", sym.tok, f"{sym.name} is a function of the C library")
        for macro in cpp.macros.values():
            if macro.file is not None and not from_reader(macro.file) and macro.name in names.LIBRARY:
                self.report.add("note", str(macro.file.path), macro.line, f"the macro {macro.name} is named as a function of "
                                "the C library", self.model.name)
        told = set()
        for at, tok in enumerate(cpp.out):
            if tok.t in names.MACROS and tok.t not in told and tok.file is not None and not from_reader(tok.file):
                told.add(tok.t)
                always = tok.t in names.ALWAYS[self.model.msvc] and \
                    (not self.model.msvc or at + 1 < len(cpp.out) and cpp.out[at + 1].t == "(")
                self.said("macro-name" if always else "note", tok, f"{tok.t} is a macro of " +
                          ("MSVC's <stdlib.h>" if self.model.msvc else "GCC's own") if always else
                          f"{tok.t} is a macro of some system's headers, if one that has it is ever included")
        unit.scope = reader.scopes[0]


def from_reader(source):
    return "c_reader" in str(source.path) or str(source.path).startswith("<")


def link(cmake, name, units, report, cpp_asks, model):
    """A program: its files, and of each library's the ones it needs, as a linker takes them"""
    target = cmake.targets[name]
    waiting = [u for u in units[name]]
    taken, defined, twice, wanted = [], {}, set(), {}
    libraries = [u for lib in cmake.linked(name) for u in units[lib]]
    index = defaultdict(list)
    for unit in libraries:
        for symbol in unit.defines:
            index[symbol].append(unit)
    asked = dict(cpp_asks.get(name, {}))
    while waiting or asked:
        if waiting:
            unit = waiting.pop()
            if unit in taken:
                continue
            taken.append(unit)
            for symbol, made in unit.defines.items():
                if symbol in defined and defined[symbol] is not unit:
                    twice.add((symbol, defined[symbol].path, unit.path))
                defined.setdefault(symbol, unit)
            new = {s: (unit, tok, sym) for s, (tok, sym) in unit.asks.items()}
        else:
            new, asked = asked, {}
        for symbol, who in new.items():
            wanted.setdefault(symbol, who)
            if symbol not in defined and index[symbol] and index[symbol][0] not in taken:
                waiting.append(index[symbol][0])
    missing = []
    for symbol, (unit, tok, sym) in wanted.items():
        if symbol in defined:
            made = defined[symbol].defines[symbol][0][0]
            if sym is not None and not MODELS[model].compatible(made.type, sym.type, False):
                report.add("conflicting-types", unit.path, tok.line, f"{symbol}: {show(sym.type)} here and {show(made.type)} "
                           f"in {short(defined[symbol].path.as_posix())}", model)
        elif symbol not in names.LIBRARY and not symbol.startswith(("SDL_", "c_reader_")):
            missing.append(symbol)
            report.add("link-missing", unit.path, tok.line if tok else 0, f"{symbol} is in no file {name} is linked with", model)
    for symbol, one, two in twice:
        report.add("link-twice", two, 0, f"{symbol} is in {short(one.as_posix())} too ({name})", model)
    if "main" not in defined and "SDL_main" not in defined and target.sources and not any(
            s.suffix == ".cpp" for s in target.sources):
        report.add("link-missing", target.sources[0], 0, f"{name} has no main", model)
    return taken, defined, wanted, missing


def headers_of(path, folders, seen):
    """Every header of the repository a file includes, and those they do"""
    for name in re.findall(r'^\s*#\s*include\s*"([^"]+)"', path.read_text(encoding="utf-8"), re.M):
        found = next((f / name for f in [path.parent, *folders] if (f / name).is_file()), None)
        if found and found.resolve() not in seen:
            seen.add(found.resolve())
            headers_of(found, folders, seen)
    return seen


def asked_by_cpp(path, declared, folders):
    """What a file of C++ asks the runtime for, by the names the headers of C it includes declare"""
    here = headers_of(path, folders, set())
    declared = {name for name, sym in declared.items() if Path(sym.file.path) in here}
    text = re.sub(r"/\*.*?\*/|//[^\n]*|\"(?:[^\"\\\n]|\\.)*\"", " ", path.read_text(encoding="utf-8"), flags=re.S)
    found = {}
    for word in re.finditer(r"(?<![\w.>])[a-z_]\w*\b", text):
        if word.group() in declared:
            found.setdefault(word.group(), text.count("\n", 0, word.start()) + 1)
    return found


def cpp_includes(path, folders, report):
    """The files a file of C++ includes that are the repository's own: are they there"""
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        found = re.match(r'\s*#\s*include\s*"([^"]+)"', line)
        if found and not any((f / found.group(1)).is_file() for f in [path.parent, *folders]):
            if not found.group(1).endswith((".hxx", "m68000-head.h", "m68000-decode.h")):
                report.add("missing-include", path, number, f"{found.group(1)}: no such file", "all")


def try_faults(models):
    """Does the reader see each of the faults of faults.py, on the computers that have it, and none where there is none?"""
    folder, wrong, seen = ROOT / "build" / "check_build", 0, 0
    folder.mkdir(parents=True, exist_ok=True)
    for number, (kind, code, *where) in enumerate([*faults.FAULTS, (None, faults.SOUND)]):
        where = where[0] if where else set(models)
        where = where & {"windows"} if kind in MSVC_ONLY else where
        for name in models:
            path = folder / f"fault_{number}.c"
            path.write_text(faults.HEAD + code, encoding="utf-8", newline="\n")
            Source.held.pop(path, None)
            report = Report("")
            Compiler(MODELS[name], report).compile(path, [], {})
            found = {k for k, *_ in report.found} - {"unasked"}
            seen += 1
            if kind is None and {k for k in found if KINDS[k][0] < 4} or kind is not None and (kind in found) != (name in where):
                wrong += 1
                print(f"  {name}: {kind or 'none'} was asked for and {', '.join(sorted(found)) or 'nothing'} found\n{code}")
                for (k, _, line, what), _ in report.found.items():
                    print(f"     {k} {line - faults.HEAD.count(chr(10))}: {what}")
    print(f"check_build: {len(faults.FAULTS)} faults of {len({f[0] for f in faults.FAULTS})} kinds and a file with none, on "
          f"{len(models)} computers: {seen} readings, {wrong} wrong")
    return 1 if wrong else 0


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--faults", action="store_true", help="try the reader itself, with a fault of each kind")
    parser.add_argument("--src", type=Path, default=ROOT / "src")
    parser.add_argument("--sound", type=Path)
    parser.add_argument("--timed", type=Path, default=ROOT / "build" / "sound_timed")
    parser.add_argument("--generated", type=Path, default=ROOT / "build" / "generated")
    parser.add_argument("--for", dest="models", default="linux,windows,big,32")
    parser.add_argument("--only", default="", help="read only the files whose path has this text")
    parser.add_argument("--all", action="store_true", help="show every finding, and not the first 12 of a kind")
    parser.add_argument("--level", type=int, default=4)
    parser.add_argument("--quiet", default="", help="kinds not to show, by commas")
    given = parser.parse_args()
    if given.faults:
        return try_faults(given.models.split(","))
    started = time.time()
    src, sound = given.src.resolve(), (given.sound or given.src / "sound").resolve()
    PLACES[:0] = [(sound.as_posix() + "/", "[sound]/"), (src.as_posix() + "/", "[src]/"),
                  (given.timed.resolve().as_posix() + "/", "[timed]/")]
    report = Report(given.only)
    said = []
    base = {"SIMPSONS_DECOMPILED_DIR": src.as_posix(), "SIMPSONS_SOUND_TIMED_DIR": given.timed.resolve().as_posix(),
            "Python3_FOUND": "TRUE", "SDL2_FOUND": "TRUE"}
    moved = [(ROOT / "src" / "sound", sound), (ROOT / "src", src), (ROOT / "build" / "generated", given.generated.resolve())]

    def build(model):
        """The build as CMake makes it on a computer"""
        windows = "TRUE" if model in ("windows", "mingw") else ""
        return Cmake(ROOT, {**base, "WIN32": windows, "MSVC": "TRUE" if model == "windows" else ""}, moved, said.append)
    cmake = build("linux")
    for line in dict.fromkeys(said):
        print("  " + line)
    for path in cmake.asked:
        if not path.is_file():
            report.add("missing-file", ROOT / "CMakeLists.txt", 0, f"include({path.name}): no such file", "all")

    # the files
    in_targets, targets = set(), cmake.targets
    for target in targets.values():
        for path in target.sources:
            in_targets.add(path)
            if not path.is_file() and "/generated/" not in path.as_posix():
                report.add("missing-file", ROOT / "CMakeLists.txt", 0, f"{target.name}: {short(path.as_posix())} is not there", "all")
        for folder in target.include:
            if not folder.is_dir() and "/generated" not in folder.as_posix():
                report.add("missing-file", ROOT / "CMakeLists.txt", 0, f"{target.name}: the folder {folder} is not there", "all")
        for _, name in target.links:
            if name not in targets and not name.startswith("SDL2::"):
                report.add("missing-file", ROOT / "CMakeLists.txt", 0, f"{target.name} is linked with {name}, which is no target",
                           "all")
    apart = []
    for folder in (ROOT / "runtime", ROOT / "ports", src, sound):
        for path in sorted(folder.rglob("*.c")):
            if path not in in_targets and not (folder == src and src / "sound" in path.parents and sound != src / "sound"):
                apart.append(short(path.as_posix()))

    totals = []
    for name in given.models.split(","):
        model = MODELS[name]
        began = time.time()
        compiler, cmake = Compiler(model, report), build(name)
        targets, units = cmake.targets, {}
        for target in targets.values():
            units[target.name] = made = []
            folders = cmake.folders(target.name)
            compiler.left_out = {kind for option in target.options for kind in LEFT_OUT.get(option, ())} if model.msvc else set()
            defines = dict((d.split("=", 1) + ["1"])[:2] for d in target.defines)
            for path in target.sources:
                if path.suffix == ".c" and path.is_file() and given.only in path.as_posix():
                    made.append(compiler.compile(path, folders, defines))
                elif path.suffix == ".cpp" and path.is_file():
                    cpp_includes(path, folders, report)
        read = [u for u in compiler.units.values()]
        lines = [f"{name}: {len(compiler.units)} files read, {compiler.functions} functions, {compiler.tokens} tokens"]
        if not given.only:
            declared = {}
            for unit in read:
                for symbol, sym in unit.scope.items():
                    if sym.kind in ("func", "var") and sym.storage != "static" and not from_reader(sym.file):
                        declared.setdefault(symbol, sym)
            cpp_asks = defaultdict(dict)
            for target in targets.values():
                for path in target.sources:
                    if path.suffix == ".cpp" and path.is_file():
                        for symbol, line in asked_by_cpp(path, declared, cmake.folders(target.name)).items():
                            cpp_asks[target.name][symbol] = (Unit(path), Tok("id", symbol, True, line, None), None)
            asked, made_all = set(), {}
            for target in targets.values():
                for unit in units[target.name]:
                    for symbol in unit.defines:
                        made_all.setdefault(symbol, unit)
                if target.kind != "executable":
                    continue
                taken, defined, wanted, missing = link(cmake, target.name, units, report, cpp_asks, name)
                asked |= set(wanted)
                lines.append(f"  {target.name}: {len(taken)} files, {len(defined)} names there, {len(wanted)} asked for, "
                             f"{len(missing)} missing")
            for symbol, unit in sorted(made_all.items()):
                if symbol not in asked and symbol not in ("main", "SDL_main"):
                    sym = unit.defines[symbol][0][0]
                    report.add("unasked", unit.path, sym.tok.line, f"{symbol} is asked for by no file of a program", name)
            for symbol, sym in declared.items():
                if symbol not in made_all and symbol not in names.LIBRARY and symbol not in ("main", "SDL_main"):
                    report.add("unasked", str(sym.file.path), sym.tok.line, f"{symbol} is declared and no file has it", name)
        headers = {p for f in ("runtime/include", "runtime/src") for p in (ROOT / f).rglob("*.h")}
        if not given.only and name == given.models.split(",")[0]:
            for path in sorted(headers - compiler.includes):
                report.add("note", path, 0, "a header no file of C read here includes", "all")
        lines[0] += f", {time.time() - began:.0f} s"
        totals += lines
    print("\n".join(totals))
    if apart:
        print(f"in no target: {', '.join(apart)}")

    quiet = set(given.quiet.split(","))
    counts = Counter()
    by_kind = defaultdict(list)
    for (kind, path, line, what), models in report.found.items():
        by_kind[kind].append((short(path), line, what, models))
        counts[KINDS[kind][0]] += 1
    every = set(given.models.split(",")) | {"all"}
    for level, title in ((1, "STOPS A BUILD"), (2, "WARNED OF, GCC -Wall or MSVC /W3"), (3, "WARNED OF, -Wextra or /W4"),
                         (4, "SAID ONLY IF ASKED")):
        if level > given.level or not counts[level]:
            continue
        print(f"\n==== {title}: {counts[level]}")
        for kind, rows in sorted(by_kind.items(), key=lambda k: -len(k[1])):
            if KINDS[kind][0] != level:
                continue
            print(f"-- {kind} ({KINDS[kind][1]}): {len(rows)}")
            if kind in quiet:
                continue
            for path, line, what, models in sorted(rows)[:None if given.all else 12]:
                where = "" if models >= every - {"all"} or "all" in models else f"  [{', '.join(sorted(models))}]"
                print(f"   {path}:{line}: {what}{where}")
    print(f"\ncheck_build: {counts[1]} that stop a build, {counts[2]} warned of, {counts[3]} more with -Wextra or /W4, "
          f"{time.time() - started:.0f} s")
    return 1 if counts[1] else 0


if __name__ == "__main__":
    sys.setrecursionlimit(20000)
    sys.exit(main())
