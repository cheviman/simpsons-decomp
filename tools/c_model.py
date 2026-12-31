# Name:        c_model.py
# Description: runs the integer C of this repository in Python: for checks on a computer with no compiler
# Version:     0.1.0
# Created:     29-12-2026
# Modified:    29-12-2026
# Author:      Sebastian Toyos
"""Turns C files into Python functions over one flat memory, so that a check can call the C itself.

It is no compiler and proves nothing about one: it takes the C this repository's sound is written in (integers,
structures, unions, pointers, arrays, function pointers, a goto to the function's end, the preprocessor's usual lines)
and stops, naming the file and the line, at what it does not know: floating point, bit fields, structures by value. It
does stop as well at a name nothing declares, a member a structure has not, a call with the wrong number of arguments
or a function nobody defines, which is what a compiler and a linker would say first.

The memory is a bytearray; a pointer is a place in it (4 bytes, as on a 32-bit machine). An integer has its C type:
what is stored is cut to its size, unsigned arithmetic wraps, an int's is left whole (checked=True stops where one
does not fit, and at a misaligned or a null access). Program(big_endian=True) keeps the integers in memory with the
high byte first, as a SuperH or a 68000 does; unaligned=True reads them a byte at a time at any place (the decompiled
sound program lays its records over odd addresses).

  program = Program(include=[...], define={...}, host={name: function})
  program.add(path) ...; module = program.link()
  module.call('name', arguments...)          the C function; host functions take and give integers
  module.address('variable'), module.read('type', address), module.field('struct type', 'member')
"""
import functools
import re
import sys
from pathlib import Path

TOKEN = re.compile(r'''
    (?P<space>[ \t\r\f\v]+|//[^\n]*|/\*.*?\*/|\\\r?\n)
  | (?P<newline>\n)
  | (?P<number>0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*(?![.\w]))
  | (?P<float>\d+\.\d*(?:[eE][-+]?\d+)?[fF]?|\d+(?:\.\d*)?[eE][-+]?\d+[fF]?)
  | (?P<name>[A-Za-z_]\w*)
  | (?P<string>"(?:[^"\\\n]|\\.)*")
  | (?P<char>'(?:[^'\\\n]|\\.)+')
  | (?P<punct>\.\.\.|<<=|>>=|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|\#\#|[-+*/%&|^~!<>=?:;,.(){}\[\]\#])
''', re.S | re.X)
ESCAPES = {'n': 10, 't': 9, 'r': 13, '0': 0, '\\': 92, "'": 39, '"': 34, 'a': 7, 'b': 8, 'f': 12, 'v': 11}


class CError(Exception):
    pass


class Goto(Exception):
    pass


class Token:
    __slots__ = ('kind', 'text', 'where', 'hidden')

    def __init__(self, kind, text, where, hidden=frozenset()):
        self.kind, self.text, self.where, self.hidden = kind, text, where, hidden

    def __repr__(self):
        return self.text


# ---- types ----

class Type:
    __slots__ = ('kind', 'size', 'align', 'signed', 'to', 'count', 'fields', 'name', 'ret', 'params', 'variadic')

    def __init__(self, kind, size=0, align=1, signed=False, to=None, count=None, name=None):
        self.kind, self.size, self.align, self.signed = kind, size, align, signed
        self.to, self.count, self.name = to, count, name
        self.fields = None
        self.ret, self.params, self.variadic = None, None, False

    def __repr__(self):
        if self.kind == 'ptr':
            return f'{self.to} *'
        if self.kind == 'array':
            return f'{self.to}[{self.count}]'
        return self.name or self.kind

    @property
    def low(self):
        return -(1 << (8 * self.size - 1)) if self.signed else 0

    @property
    def high(self):
        return (1 << (8 * self.size - (1 if self.signed else 0))) - 1


def integer(name, size, signed):
    return Type('int', size, size, signed, name=name)


VOID = Type('void', 1, 1, name='void')
BOOL = Type('bool', 1, 1, False, name='bool')
S8, U8 = integer('int8_t', 1, True), integer('uint8_t', 1, False)
S16, U16 = integer('int16_t', 2, True), integer('uint16_t', 2, False)
S32, U32 = integer('int32_t', 4, True), integer('uint32_t', 4, False)
S64, U64 = integer('int64_t', 8, True), integer('uint64_t', 8, False)
TYPES = {'int8_t': S8, 'uint8_t': U8, 'int16_t': S16, 'uint16_t': U16, 'int32_t': S32, 'uint32_t': U32,
         'int64_t': S64, 'uint64_t': U64, 'size_t': U32, 'bool': BOOL, '_Bool': BOOL, 'uintptr_t': U32, 'intptr_t': S32,
         'ptrdiff_t': S32, 'FILE': VOID, 'va_list': U32}
INTEGERS = ('int', 'bool')


def pointer(to):
    return Type('ptr', 4, 4, False, to=to)


def array(to, count):
    return Type('array', to.size * (count or 0), to.align, to=to, count=count)


def same_shape(a, b):
    return a.kind == b.kind and a.size == b.size and a.signed == b.signed


class Value:
    """An expression: its Python code, its type, the range its value is in, and the place it is (an lvalue)"""
    __slots__ = ('code', 'type', 'low', 'high', 'place', 'local')

    def __init__(self, code, type_, low=None, high=None, place=None, local=None):
        self.code, self.type, self.place, self.local = code, type_, place, local
        if type_.kind in INTEGERS:
            self.low = type_.low if low is None else low
            self.high = type_.high if high is None else high
        else:
            self.low, self.high = low, high

    @property
    def constant(self):
        return self.low if self.low is not None and self.low == self.high and self.code.lstrip('-').isdigit() else None


def number(value, type_=S32):
    return Value(str(value), type_, value, value)


class Program:
    def __init__(self, include=(), define=None, host=None, ignore=(), big_endian=False, unaligned=False,
                 checked=False, replace=(),
                 files=None):
        self.include = [Path(folder) for folder in include]
        self.define = {name: str(value) for name, value in (define or {}).items()}
        self.host, self.ignore = dict(host or {}), set(ignore)
        self.big_endian, self.unaligned, self.checked = big_endian, unaligned, checked
        self.replace = set(replace)         # functions whose C is left out: the host gives them
        self.given = dict(files or {})      # headers in place of the ones on disk: name -> text
        self.next_place = 0x1000
        self.data = {}                      # place -> bytes
        self.relocations = []               # (place, type, code)
        self.globals = {}                   # name -> Type of every file's externals
        self.places = {}                    # mangled name -> place
        self.functions = {}                 # mangled name -> Type
        self.defined = {}                   # mangled name -> parameters' count
        self.lines = []
        self.structs = {}
        self.typedefs = dict(TYPES)
        self.used = {}
        self.files = []

    def allocate(self, size, align=8):
        self.next_place = (self.next_place + align - 1) & ~(align - 1)
        place = self.next_place
        self.next_place += max(size, 1)
        return place

    def add(self, path):
        self.files.append(Path(path))
        File(self, Path(path)).compile()

    def link(self, memory=1 << 24):
        return Module(self, memory)

    # -- the code of an access

    def load(self, type_, place):
        if type_.kind in ('array', 'struct', 'func'):
            return place
        size, signed = type_.size, type_.signed
        if self.checked:
            return f'ck_load({place}, {size}, {signed})'
        if size == 1:
            return f'((M[{place}] ^ 128) - 128)' if signed else f'M[{place}]'
        if self.big_endian or self.unaligned:
            at = f'(t_ := {place})'
            order = range(size - 1, -1, -1) if not self.big_endian else range(size)
            parts = []
            for index, offset in enumerate(order):
                spot = at if index == 0 else 't_'
                if index == 0 and offset:
                    spot = f'{at} + {offset}'
                elif offset:
                    spot = f't_ + {offset}'
                shift = 8 * (size - 1 - index)
                parts.append(f'M[{spot}] << {shift}' if shift else f'M[{spot}]')
            whole = '(' + ' | '.join(parts) + ')'
            if signed:
                half = 1 << (8 * size - 1)
                return f'(({whole} ^ {half}) - {half})'
            return whole
        view = {2: 'H', 4: 'I', 8: 'Q'}[size]
        return f'{view.lower() if signed else view}M[({place}) >> {size.bit_length() - 1}]'

    def store(self, type_, place, code, fits):
        """The statement that keeps 'code' (cut to the type's size already when 'fits') at a place"""
        size = type_.size
        mask = (1 << 8 * size) - 1
        value = code if fits and not type_.signed else f'({code}) & {mask}'
        if self.checked:
            return f'ck_store({place}, {value}, {size})'
        if size == 1:
            return f'M[{place}] = {value}'
        if self.big_endian or self.unaligned:
            order = 'big' if self.big_endian else 'little'
            return f'store_{order}({place}, {value}, {size})'
        view = {2: 'H', 4: 'I', 8: 'Q'}[size]
        return f'{view}M[({place}) >> {size.bit_length() - 1}] = {value}'


class Macro:
    __slots__ = ('parameters', 'body', 'variadic')

    def __init__(self, parameters, body):
        self.parameters, self.body = parameters, body


class File:
    """One C file: the preprocessor, the parser and the Python it gives, in a pass"""

    def __init__(self, program, path):
        self.program, self.path = program, path
        self.macros = {name: Macro(None, self.scan(text, 'define')) for name, text in program.define.items()}
        for name, value in (('UINT8_MAX', '255'), ('UINT16_MAX', '65535'), ('INT16_MAX', '32767'), ('NULL', '((void *)0)'), ('SEEK_SET', '0'), ('SEEK_CUR', '1'), ('SEEK_END', '2'),
                            ('stderr', '((FILE *)1)'),
                            ('UINT32_MAX', '0xFFFFFFFFu'), ('INT32_MAX', '2147483647'), ('true', '1'), ('false', '0'),
                            ('SIZE_MAX', '0xFFFFFFFFu')):
            self.macros.setdefault(name, Macro(None, self.scan(value, 'define')))
        self.statics = {}               # name -> mangled
        self.scopes = [{}]              # name -> ('var', type, place code | None, python name) | ('enum', value)
        self.tokens, self.at = [], 0
        self.sources = {}
        self.pack = None
        self.out, self.depth = [], 0
        self.function = None
        self.labels = 0

    def fail(self, message, token=None):
        token = token or (self.tokens[self.at] if self.at < len(self.tokens) else None)
        where = token.where if token else self.path.name
        raise CError(f'{where}: {message}' + (f' (at {token.text!r})' if token else ''))

    # ---- the preprocessor ----

    @staticmethod
    def scan(text, name):
        tokens, at, line = [], 0, 1
        while at < len(text):
            match = TOKEN.match(text, at)
            if not match:
                raise CError(f'{name}:{line}: a character it does not read: {text[at:at + 10]!r}')
            kind, found = match.lastgroup, match.group()
            if kind != 'space':
                tokens.append(Token(kind, found, f'{name}:{line}'))
            line += found.count('\n')
            at = match.end()
        return tokens

    def preprocess(self, path):
        try:
            text = Path(path).read_text(encoding='utf-8')
        except OSError as problem:
            raise CError(f'{path}: {problem}')
        return self.lines_of(text, Path(path))

    def lines_of(self, text, path):
        self.sources[path.name] = text.split('\n')
        tokens = self.scan(text, path.name)
        out, at, conditions = [], 0, []
        pending = []
        while at < len(tokens):
            start = at
            while at < len(tokens) and tokens[at].kind != 'newline':
                at += 1
            line = tokens[start:at]
            at += 1
            if line and line[0].text == '#':
                active = all(each[0] for each in conditions)
                if active and pending:
                    out += self.expand(pending)
                    pending = []
                self.directive(line[1:], conditions, active, out, path)
            elif all(each[0] for each in conditions):
                pending += line
        out += self.expand(pending)
        return out

    def directive(self, line, conditions, active, out, path):
        if not line:
            return
        word, rest = line[0].text, line[1:]
        if word in ('ifdef', 'ifndef'):
            value = (rest[0].text in self.macros) == (word == 'ifdef')
            conditions.append([value, value])
        elif word == 'if':
            value = bool(self.condition(rest)) if active else False
            conditions.append([value, value])
        elif word == 'elif':
            outer = all(each[0] for each in conditions[:-1])
            value = outer and not conditions[-1][1] and bool(self.condition(rest))
            conditions[-1] = [value, conditions[-1][1] or value]
        elif word == 'else':
            conditions[-1] = [not conditions[-1][1], True]
        elif word == 'endif':
            conditions.pop()
        elif not active:
            return
        elif word == 'pragma':
            text = ''.join(each.text for each in rest)
            if text in ('pack(push,1)', 'pack(pop)'):
                out.append(Token('pack', 1 if 'push' in text else None, line[0].where))
        elif word == 'undef':
            self.macros.pop(rest[0].text, None)
        elif word == 'error':
            raise CError(f'{line[0].where}: #error ' + ' '.join(each.text for each in rest))
        elif word == 'include':
            if rest[0].kind != 'string':
                return              # (the C library's: what this knows of it is built in)
            name = rest[0].text[1:-1]
            if name in self.program.given:
                out += self.lines_of(self.program.given[name], Path(name))
                return
            for folder in [path.parent, *self.program.include]:
                if (folder / name).exists():
                    out += self.preprocess(folder / name)
                    return
            raise CError(f'{rest[0].where}: no file {name}')
        elif word == 'define':
            name, body = rest[0], rest[1:]
            source = None
            # (a macro with parameters: its parenthesis touches its name, which the tokens do not say)
            if body and body[0].text == '(' and self.touches(path, name):
                parameters, index = [], 1
                while body[index].text != ')':
                    if body[index].text != ',':
                        parameters.append(body[index].text)
                    index += 1
                source, body = parameters, body[index + 1:]
            self.macros[name.text] = Macro(source, body)
        else:
            raise CError(f'{line[0].where}: a line it does not read: #{word}')

    def touches(self, path, name):
        line = self.sources[path.name][int(name.where.rsplit(':', 1)[1]) - 1]
        return re.search(r'define\s+' + re.escape(name.text) + r'\(', line) is not None

    def condition(self, tokens):
        done, index = [], 0
        while index < len(tokens):
            each = tokens[index]
            if each.text == 'defined':
                index += 1
                bracket = tokens[index].text == '('
                index += bracket
                done.append(Token('number', '1' if tokens[index].text in self.macros else '0', each.where))
                index += 1 + bracket
                continue
            done.append(each)
            index += 1
        done = [Token('number', '0', each.where) if each.kind == 'name' else each for each in self.expand(done)]
        text = ' '.join(re.sub(r'(?<=[0-9a-fA-F])[uUlL]+$', '', each.text) for each in done)
        text = text.replace('&&', ' and ').replace('||', ' or ')
        text = re.sub(r'!(?!=)', ' not ', text)
        # (the text is numbers and operators by now: every name became 0 above)
        return eval(text, {'__builtins__': {}})

    def expand(self, tokens):
        out, stack = [], list(reversed(tokens))
        while stack:
            each = stack.pop()
            macro = self.macros.get(each.text) if each.kind == 'name' and each.text not in each.hidden else None
            if macro is None:
                if each.kind != 'newline':
                    out.append(each)
                continue
            hidden = each.hidden | {each.text}
            if macro.parameters is None:
                body = self.paste(macro.body, {}, {})
            else:
                look = len(stack) - 1
                while look >= 0 and stack[look].kind == 'newline':
                    look -= 1
                if look < 0 or stack[look].text != '(':
                    out.append(each)
                    continue
                del stack[look:]
                arguments, current, level = [], [], 0
                while True:
                    if not stack:
                        self.fail(f'the call of the macro {each.text} does not end', each)
                    token = stack.pop()
                    if token.kind == 'newline':
                        continue
                    if token.text == ')' and level == 0:
                        break
                    if token.text == ',' and level == 0:
                        arguments.append(current)
                        current = []
                        continue
                    level += (token.text in '([{') - (token.text in ')]}') if token.kind == 'punct' else 0
                    current.append(token)
                if current or arguments or macro.parameters:
                    arguments.append(current)
                if len(arguments) != len(macro.parameters):
                    self.fail(f'the macro {each.text} takes {len(macro.parameters)} arguments', each)
                raw = dict(zip(macro.parameters, arguments))
                body = self.paste(macro.body, raw, {name: self.expand(list(given)) for name, given in raw.items()})
            for token in reversed(body):
                stack.append(Token(token.kind, token.text, each.where, token.hidden | hidden))
        return out

    def paste(self, body, raw, expanded):
        out, index = [], 0
        while index < len(body):
            each = body[index]
            if each.kind == 'newline':
                index += 1
                continue
            if each.text == '#' and index + 1 < len(body) and body[index + 1].text in raw:
                text = ' '.join(token.text for token in raw[body[index + 1].text])
                out.append(Token('string', '"' + text.replace('\\', '\\\\').replace('"', '\\"') + '"', each.where))
                index += 2
                continue
            joined = index + 1 < len(body) and body[index + 1].text == '##'
            part = raw[each.text] if each.text in raw and joined else expanded.get(each.text) if each.text in raw \
                else [each]
            if out and index and body[index - 1].text == '##':
                part = raw[each.text] if each.text in raw else [each]
                left = out.pop()
                text = left.text + (part[0].text if part else '')
                glued = self.scan(text, 'paste')
                out += [Token(token.kind, token.text, each.where) for token in glued] + list(part[1:])
            elif each.text != '##':
                out += part
            index += 1
        return out

    # ---- the parser's helpers ----

    def peek(self, ahead=0):
        return self.tokens[self.at + ahead].text if self.at + ahead < len(self.tokens) else None

    def take(self, text=None):
        if self.at >= len(self.tokens):
            raise CError(f'{self.path.name}: the file ends inside something')
        token = self.tokens[self.at]
        if text is not None and token.text != text:
            self.fail(f'{text!r} was expected')
        self.at += 1
        return token

    def accept(self, text):
        if self.peek() == text:
            self.at += 1
            return True
        return False

    def look_up(self, name):
        for scope in reversed(self.scopes):
            if name in scope:
                return scope[name]
        return None

    def emit(self, line):
        self.out.append('\t' * self.depth + line)

    # ---- declarations ----

    QUALIFIERS = {'const', 'volatile', 'register', 'inline', 'static', 'extern', 'typedef', 'restrict', '_Noreturn'}
    WORDS = {'int', 'char', 'short', 'long', 'unsigned', 'signed', 'void', 'struct', 'union', 'enum', 'float', 'double'}

    def starts_type(self, ahead=0):
        token = self.tokens[self.at + ahead] if self.at + ahead < len(self.tokens) else None
        if token is None or token.kind != 'name':
            return False
        if token.text == '_Static_assert':
            return True
        if token.text in self.QUALIFIERS or token.text in self.WORDS or token.text == '__typeof__':
            return True
        found = self.look_up(token.text)
        return found is None and token.text in self.program.typedefs

    def specifiers(self):
        """The type a declaration starts with, and its storage words"""
        storage, words, found = set(), [], None
        while True:
            text = self.peek()
            if text in ('struct', 'union'):
                found = self.structure()
            elif text == 'enum':
                found = self.enumeration()
            elif text == '_Alignas':
                # (its alignment is not kept: nothing here minds)
                self.take()
                self.take('(')
                while not self.accept(')'):
                    self.take()
            elif text == '__typeof__':
                self.take()
                self.take('(')
                found = self.type_name() if self.starts_type() else self.expression().type
                self.take(')')
            elif text in self.QUALIFIERS:
                storage.add(self.take().text)
            elif text in self.WORDS:
                words.append(self.take().text)
            elif found is None and not words and text in self.program.typedefs and self.look_up(text) is None:
                found = self.program.typedefs[self.take().text]
            else:
                break
        if found is None:
            if 'float' in words or 'double' in words:
                self.fail('floating point is not in what this runs')
            if not words:
                self.fail('a type was expected')
            signed = 'unsigned' not in words
            if words == ['void']:
                found = VOID
            elif 'char' in words:
                found = S8 if signed else U8
            elif 'short' in words:
                found = S16 if signed else U16
            elif words.count('long') == 2:
                found = S64 if signed else U64
            else:
                found = S32 if signed else U32
        return found, storage

    def structure(self):
        start = self.take()
        union = start.text == 'union'
        # (one with no name is the same type in every file that reads its header)
        tag = self.take().text if self.tokens[self.at].kind == 'name' else (start.where,)
        found = self.program.structs.get(tag)
        if found is None:
            found = Type('struct', 0, 1, name=f'struct {tag if isinstance(tag, str) else "(no name)"}')
            self.program.structs[tag] = found
        if self.accept('{'):
            again = found.fields
            fields, offset, align, size = {}, 0, 1, 0
            while not self.accept('}'):
                base, _ = self.specifiers()
                if self.accept(';'):
                    # a member with no name: its own members are the structure's
                    unit = self.pack or base.align
                    offset = 0 if union else (offset + unit - 1) & ~(unit - 1)
                    for name, (inside, type_) in base.fields.items():
                        fields[name] = (offset + inside, type_)
                    align, size = max(align, unit), max(size, offset + base.size)
                    offset += base.size
                    continue
                while True:
                    name, type_ = self.declarator(base)
                    if self.peek() == ':':
                        self.fail('a bit field is not in what this runs')
                    unit = self.pack or type_.align
                    offset = 0 if union else (offset + unit - 1) & ~(unit - 1)
                    if name in fields:
                        self.fail(f'two members {name}')
                    if type_.kind == 'struct' and type_.fields is None:
                        self.fail(f'{type_} has no size here')
                    fields[name] = (offset, type_)
                    align, size = max(align, unit), max(size, offset + type_.size)
                    offset += type_.size
                    if not self.accept(','):
                        break
                self.take(';')
            if again is None:
                found.fields, found.align = fields, align
                found.size = (size + align - 1) & ~(align - 1)
            elif again.keys() != fields.keys():
                self.fail(f'{found} is defined twice')
        return found

    def enumeration(self):
        self.take('enum')
        if self.tokens[self.at].kind == 'name':
            self.take()
        if self.accept('{'):
            value = 0
            while not self.accept('}'):
                name = self.take().text
                if self.accept('='):
                    value = self.constant()
                self.scopes[0 if self.function is None else -1][name] = ('enum', value)
                value += 1
                if not self.accept(','):
                    self.take('}')
                    break
        return S32

    def constant(self):
        value = self.conditional()
        if value.constant is None:
            self.fail('a constant was expected')
        return value.constant

    def declarator(self, base):
        """The name (or None) and the type a declarator makes of 'base'"""
        while self.accept('*'):
            base = pointer(base)
            while self.peek() in ('const', 'volatile', 'restrict'):
                self.take()
        inner = None
        name = None
        if self.peek() == '(' and (self.peek(1) in ('*', '(')):
            self.take('(')
            inner = self.at
            level = 1
            while level:
                text = self.take().text
                level += (text == '(') - (text == ')')
        elif self.at < len(self.tokens) and self.tokens[self.at].kind == 'name':
            name = self.take().text
        base = self.suffix(base)
        if inner is not None:
            end = self.at
            self.at = inner
            name, base = self.declarator(base)
            self.take(')')
            self.at = end
        return name, base

    def suffix(self, base):
        if self.accept('['):
            count = None if self.peek() == ']' else self.constant()
            self.take(']')
            to = self.suffix(base)
            if to.kind == 'struct' and to.fields is None:
                self.fail(f'an array of {to}, which has no size here')
            return array(to, count)
        if self.accept('('):
            found = Type('func', 1, 1)
            found.ret, found.params = base, []
            self.parameter_names = []
            if self.peek() == 'void' and self.peek(1) == ')':
                self.take()
            names = []
            while not self.accept(')'):
                if self.accept('...'):
                    found.variadic = True
                    continue
                type_, _ = self.specifiers()
                name, type_ = self.declarator(type_)
                if type_.kind == 'array':
                    type_ = pointer(type_.to)
                elif type_.kind == 'func':
                    type_ = pointer(type_)
                elif type_.kind == 'struct':
                    self.fail('a structure by value is not in what this runs')
                found.params.append(type_)
                names.append(name)
                self.accept(',')
            self.parameter_names = names
            return found
        return base

    def type_name(self):
        base, _ = self.specifiers()
        _, found = self.declarator(base)
        return found

    def mangled(self, name):
        return self.statics.get(name, name)

    def compile(self):
        self.tokens = self.preprocess(self.path)
        while self.at < len(self.tokens):
            if self.accept(';'):
                continue
            if self.tokens[self.at].kind == 'pack':
                self.pack = self.take().text
                continue
            self.declaration(outside=True)
        self.program.lines += self.out

    def declaration(self, outside=False):
        if self.accept('_Static_assert'):
            self.take('(')
            holds = self.constant()
            self.take(',')
            said = self.string_bytes()
            self.take(')')
            self.take(';')
            if not holds:
                self.fail(f'a _Static_assert that does not hold: {said[:-1].decode()}')
            return
        base, storage = self.specifiers()
        if self.accept(';'):
            return
        first = True
        while True:
            start = self.tokens[self.at]
            name, type_ = self.declarator(base)
            names = getattr(self, 'parameter_names', [])
            if name is None:
                self.fail('a name was expected')
            if 'typedef' in storage:
                known = self.program.typedefs.get(name)
                if known is not None and known.kind != type_.kind:
                    self.fail(f'{name} is already another type')
                if known is None or known.kind == 'int' or known.kind == 'struct':
                    self.program.typedefs[name] = type_
                    if type_.kind == 'struct' and type_.name == 'struct (no name)':
                        type_.name = name
            elif type_.kind == 'func':
                self.function_declared(name, type_, storage, start)
                if first and self.peek() == '{':
                    self.function_body(name, type_, names, start)
                    return
            elif outside or 'extern' in storage or 'static' in storage:
                self.global_variable(name, type_, storage, outside)
            else:
                self.local_variable(name, type_)
            first = False
            if not self.accept(','):
                break
        self.take(';')

    def function_declared(self, name, type_, storage, token):
        if 'static' in storage and name not in self.statics:
            self.statics[name] = f'{name}__{re.sub(r"[^A-Za-z0-9]", "_", self.path.stem)}'
        mangled = self.mangled(name)
        known = self.program.functions.get(mangled)
        if known is not None and (len(known.params) != len(type_.params)
                                  or not all(same_shape(a, b) for a, b in zip(known.params, type_.params))
                                  or known.ret.kind != type_.ret.kind or known.ret.size != type_.ret.size):
            self.fail(f'{name} is declared in two ways', token)
        self.program.functions.setdefault(mangled, type_)

    def global_variable(self, name, type_, storage, outside):
        program = self.program
        if 'static' in storage:
            self.labels += 1
            unique = f'{name}__{re.sub(r"[^A-Za-z0-9]", "_", self.path.stem)}'
            if not outside:
                unique += f'__{self.labels}'
            self.scopes[-1][name] = ('var', type_, f'@{unique}@', None)
        else:
            unique = name
            known = program.globals.get(name)
            if known is not None and (known.kind != type_.kind or known.kind == 'int' and not same_shape(known, type_)):
                self.fail(f'{name} is declared in two ways')
            if known is None or known.kind == 'array' and known.count is None:
                program.globals[name] = type_
            self.scopes[0][name] = ('var', type_, f'@{unique}@', None)
        if 'extern' in storage and self.peek() != '=':
            return
        if self.accept('='):
            start = self.at
            if type_.kind == 'array' and type_.count is None:
                type_ = array(type_.to, self.count_initializer(type_.to))
                self.at = start
                for scope in (self.scopes[-1], self.scopes[0]):
                    if name in scope and scope[name][2] == f'@{unique}@':
                        scope[name] = ('var', type_, f'@{unique}@', None)
                if unique == name:
                    program.globals[name] = type_
            place = self.define(unique, type_)
            image = bytearray(type_.size)
            self.static_initializer(type_, place, 0, image)
            program.data[place] = image
        elif unique not in program.places:
            if type_.kind == 'array' and type_.count is None or type_.size == 0:
                self.fail(f'{name} has no size')
            self.define(unique, type_)

    def define(self, unique, type_):
        if unique in self.program.places and self.program.places[unique] in self.program.data:
            self.fail(f'{unique} is defined twice')
        if unique in self.program.places:
            return self.program.places[unique]
        place = self.program.allocate(type_.size, max(type_.align, 4))
        self.program.places[unique] = place
        return place

    def count_initializer(self, element):
        """How many elements an initializer with no size gives"""
        if self.tokens[self.at].kind == 'string':
            return len(self.string_bytes())
        self.take('{')
        index = most = 0
        while self.peek() != '}':
            if self.accept('['):
                index = self.constant()
                self.take(']')
                self.take('=')
            level = 0
            while level or self.peek() not in (',', '}'):
                text = self.take().text
                level += (text in ('(', '{', '[')) - (text in (')', '}', ']'))
            index += 1
            most = max(most, index)
            self.accept(',')
        self.take('}')
        return most

    def static_initializer(self, type_, base, offset, image):
        if type_.kind == 'array':
            if self.tokens[self.at].kind == 'string':
                text = self.string_bytes()
                image[offset:offset + len(text)] = text
                return
            self.take('{')
            index = 0
            while not self.accept('}'):
                if self.accept('['):
                    index = self.constant()
                    self.take(']')
                    self.take('=')
                if type_.count is not None and index >= type_.count:
                    self.fail(f'more values than the array\'s {type_.count}')
                self.static_initializer(type_.to, base, offset + index * type_.to.size, image)
                index += 1
                if not self.accept(','):
                    self.take('}')
                    break
            return
        if type_.kind == 'struct':
            self.take('{')
            names, index = list(type_.fields), 0
            while not self.accept('}'):
                if self.accept('.'):
                    member = self.take().text
                    if member not in type_.fields:
                        self.fail(f'{type_} has no member {member}')
                    index = names.index(member)
                    self.take('=')
                if index >= len(names):
                    self.fail(f'more values than the members of {type_}')
                inside, member_type = type_.fields[names[index]]
                self.static_initializer(member_type, base, offset + inside, image)
                index += 1
                if not self.accept(','):
                    self.take('}')
                    break
            return
        braces = self.accept('{')
        value = self.convert(self.assignment(), type_)
        if braces:
            self.accept(',')
            self.take('}')
        if value.constant is not None:
            order = 'big' if self.program.big_endian else 'little'
            image[offset:offset + type_.size] = (value.constant & (1 << 8 * type_.size) - 1).to_bytes(type_.size, order)
        else:
            self.program.relocations.append((base + offset, type_, value.code, self.tokens[self.at].where))

    def string_bytes(self):
        out = bytearray()
        while self.at < len(self.tokens) and self.tokens[self.at].kind == 'string':
            text, at = self.take().text[1:-1], 0
            while at < len(text):
                if text[at] != '\\':
                    out += text[at].encode('utf-8')
                    at += 1
                elif text[at + 1] == 'x':
                    digits = re.match(r'[0-9a-fA-F]+', text[at + 2:]).group()
                    out.append(int(digits, 16) & 0xFF)
                    at += 2 + len(digits)
                else:
                    out.append(ESCAPES[text[at + 1]])
                    at += 2
        out.append(0)
        return out

    # ---- functions ----

    def function_body(self, name, type_, names, token):
        mangled = self.mangled(name)
        if mangled in self.program.defined:
            self.fail(f'{name} is defined twice', token)
        self.program.defined[mangled] = len(type_.params)
        skipped = mangled in self.program.replace
        before = len(self.out)
        self.function = type_
        self.python_names = {}
        self.frame = 0
        self.loops = []
        # the names whose address the body takes live in memory: '&' before a name with no operand before it
        level, at, taken = 0, self.at, set()
        gone, self.marks = set(), []
        while True:
            text = self.tokens[at].text
            level += (text == '{') - (text == '}')
            if text == 'goto':
                gone.add(self.tokens[at + 1].text)
            elif text in gone and self.tokens[at + 1].text == ':' and self.tokens[at - 1].text in (';', '}'):
                self.marks.append(text)
            if text == '&' and self.tokens[at + 1].kind == 'name':
                previous = self.tokens[at - 1]
                if not (previous.kind in ('name', 'number') and previous.text != 'return' or previous.text in (')', ']')):
                    taken.add(self.tokens[at + 1].text)
            at += 1
            if not level:
                break
        self.taken = taken
        self.scopes.append({})
        parameters, moved = [], []
        for index, (each, parameter) in enumerate(zip(type_.params, names)):
            if parameter is None:
                parameters.append(f'unused_{index}')
                continue
            python = self.local_name(parameter)
            parameters.append(python)
            if parameter in taken:
                place = self.frame_place(each)
                moved.append((each, place, python))
                self.scopes[-1][parameter] = ('var', each, place, None)
            else:
                self.scopes[-1][parameter] = ('var', each, None, python)
        if type_.variadic:
            parameters.append('*given')
        self.emit(f'def f_{mangled}({", ".join(parameters)}):')
        self.depth += 1
        opening = len(self.out)
        for each, place, python in moved:
            self.emit(self.program.store(each, place, python, False))
        for _ in self.marks:
            self.emit('try:')
            self.depth += 1
        self.marked = self.depth
        self.block()
        if self.marks:
            self.fail(f'{name}: a goto to nowhere', token)
        self.depth -= 1
        if self.frame:
            size = (self.frame + 15) & ~15
            tabs = '\t' * (self.depth + 1)
            body = ['\t' + line for line in self.out[opening:]]
            self.out[opening:] = [f'{tabs}fp_ = STACK[0]', f'{tabs}STACK[0] = fp_ + {size}', f'{tabs}try:', *body,
                                  f'{tabs}\tpass', f'{tabs}finally:', f'{tabs}\tSTACK[0] = fp_']
        elif len(self.out) == opening:
            self.out.append('\t' * (self.depth + 1) + 'pass')
        if any('#' in line and ('BREAK#' in line or 'CONTINUE#' in line) for line in self.out[before:]):
            self.fail(f'{name}: a break or a continue out of place', token)
        if skipped:
            del self.out[before:]
        self.scopes.pop()
        self.function = None

    def local_name(self, name):
        count = self.python_names.get(name, 0)
        self.python_names[name] = count + 1
        return f'v_{name}' + (f'_{count}' if count else '')

    def frame_place(self, type_):
        align = max(type_.align, 4)
        self.frame = (self.frame + align - 1) & ~(align - 1)
        place = f'(fp_ + {self.frame})'
        self.frame += type_.size
        return place

    def local_variable(self, name, type_):
        if type_.kind == 'array' and type_.count is None:
            start = self.at
            self.take('=')
            type_ = array(type_.to, self.count_initializer(type_.to))
            self.at = start
        in_memory = type_.kind in ('array', 'struct') or name in self.taken
        if type_.kind == 'struct' and type_.fields is None or type_.kind == 'void':
            self.fail(f'{name} has no size')
        if in_memory:
            place = self.frame_place(type_)
            entry = ('var', type_, place, None)
        else:
            entry = ('var', type_, None, self.local_name(name))
        if self.accept('='):
            if type_.kind in ('array', 'struct') and (self.peek() == '{' or self.tokens[self.at].kind == 'string'):
                self.scopes[-1][name] = entry
                self.emit(f'clear({place}, {type_.size})')
                self.local_initializer(type_, place)
                return
            value = self.convert(self.assignment(), type_)
            self.scopes[-1][name] = entry
            if type_.kind == 'struct':
                self.emit(f'copy({place}, {value.code}, {type_.size})')
            elif in_memory:
                self.emit(self.program.store(type_, place, value.code, True))
            else:
                self.emit(f'{entry[3]} = {value.code}')
            return
        self.scopes[-1][name] = entry

    def local_initializer(self, type_, place):
        if type_.kind == 'array' and self.tokens[self.at].kind == 'string':
            text = self.string_bytes()
            for index, each in enumerate(text):
                self.emit(f'M[{place} + {index}] = {each}')
            return
        if type_.kind in ('array', 'struct') and self.peek() == '{':
            self.take('{')
            names, index = list(type_.fields) if type_.kind == 'struct' else None, 0
            while not self.accept('}'):
                if self.accept('['):
                    index = self.constant()
                    self.take(']')
                    self.take('=')
                elif self.accept('.'):
                    member = self.take().text
                    if member not in type_.fields:
                        self.fail(f'{type_} has no member {member}')
                    index = names.index(member)
                    self.take('=')
                if names is not None:
                    offset, element = type_.fields[names[index]]
                else:
                    if index >= type_.count:
                        self.fail('more values than the array has')
                    offset, element = index * type_.to.size, type_.to
                self.local_initializer(element, f'({place} + {offset})')
                index += 1
                if not self.accept(','):
                    self.take('}')
                    break
            return
        value = self.convert(self.assignment(), type_)
        if type_.kind == 'struct':
            self.emit(f'copy({place}, {value.code}, {type_.size})')
        else:
            self.emit(self.program.store(type_, place, value.code, True))

    # ---- statements ----

    def block(self):
        """A compound statement; True when nothing after it is reached"""
        self.take('{')
        self.scopes.append({})
        ended = False
        while not self.accept('}'):
            ended = self.statement()
        self.scopes.pop()
        return ended

    def body(self):
        """A statement in a block of Python of its own"""
        self.depth += 1
        start = len(self.out)
        self.scopes.append({})
        ended = self.statement()
        self.scopes.pop()
        if len(self.out) == start:
            self.emit('pass')
        self.depth -= 1
        return ended

    def statement(self):
        token = self.tokens[self.at]
        text = token.text
        if text == '{':
            return self.block()
        if text == ';':
            self.take()
            return False
        if text == 'if':
            self.take()
            self.take('(')
            condition = self.truth(self.expression())
            self.take(')')
            self.emit(f'if {condition}:')
            first = self.body()
            if self.accept('else'):
                self.emit('else:')
                return self.body() and first
            return False
        if text in ('while', 'for', 'do'):
            self.loop(text)
            return False
        if text == 'switch':
            self.switch()
            return False
        if text == 'break':
            self.take()
            self.take(';')
            if not self.loops:
                self.fail('a break outside a loop', token)
            kind, label = self.loops[-1]
            self.emit('break' if kind == 'loop' else f'BREAK#{label}')
            return True
        if text == 'continue':
            self.take()
            self.take(';')
            for kind, label in reversed(self.loops):
                if kind == 'loop':
                    self.emit(f'CONTINUE#{label}')
                    return True
            self.fail('a continue outside a loop', token)
        if text == 'return':
            self.take()
            if self.accept(';'):
                if self.function.ret.kind != 'void':
                    self.fail('a return with no value', token)
                self.emit('return')
            else:
                if self.function.ret.kind == 'void':
                    self.fail('a return with a value', token)
                value = self.convert(self.expression(), self.function.ret)
                self.take(';')
                self.emit(f'return {value.code}')
            return True
        if text == 'goto':
            self.take()
            label = self.take().text
            if label not in self.marks:
                self.fail('a goto back, or to no label', token)
            self.take(';')
            self.emit(f'raise Goto({label!r})')
            return True
        if self.peek(1) == ':' and token.kind == 'name' and text != 'default':
            # (what is before it, back to the function's start, is a 'try' the gotos leave)
            if self.marks[:1] != [text] or self.depth != self.marked:
                self.fail('a label only at the end of a function is in what this runs', token)
            self.take()
            self.take()
            self.marks.pop(0)
            self.depth -= 1
            self.marked -= 1
            self.emit('except Goto as left_:')
            self.emit(f'\tif left_.args[0] != {text!r}: raise')
            return False
        if self.starts_type():
            self.declaration()
            return False
        self.expression_statement()
        self.take(';')
        return False

    def loop(self, kind):
        self.take()
        self.labels += 1
        label = self.labels
        steps = []
        self.scopes.append({})
        condition = 'True'
        if kind == 'for':
            self.take('(')
            if not self.accept(';'):
                if self.starts_type():
                    self.declaration()
                else:
                    self.expression_statement(comma=True)
                    self.take(';')
            if self.peek() != ';':
                condition = self.truth(self.expression())
            self.take(';')
            if self.peek() != ')':
                kept, self.out, depth, self.depth = self.out, [], self.depth, 0
                self.expression_statement(comma=True)
                steps, self.out, self.depth = self.out, kept, depth
            self.take(')')
        elif kind == 'while':
            self.take('(')
            condition = self.truth(self.expression())
            self.take(')')
        head = len(self.out)
        self.emit('while True:' if kind == 'do' else f'while {condition}:')
        self.loops.append(('loop', label))
        ended = self.body()
        self.loops.pop()
        inside = '\t' * (self.depth + 1)
        if kind == 'do':
            self.take('while')
            self.take('(')
            # (what the test works out first, the place a "--" steps, is done in the loop, before it)
            kept, self.out, depth, self.depth = self.out, [], self.depth, 0
            condition = self.truth(self.expression())
            steps, self.out, self.depth = self.out, kept, depth
            self.take(')')
            self.take(';')
            steps += [f'if not ({condition}):', '\tbreak']
        if not ended:
            self.out += [inside + line for line in steps]
        marker = f'CONTINUE#{label}'
        done = self.out[:head + 1]
        for line in self.out[head + 1:]:
            if line.lstrip('\t') == marker:
                tabs = line[:len(line) - len(marker)]
                done += [tabs + step for step in steps] + [tabs + 'continue']
            else:
                done.append(line)
        self.out = done
        self.scopes.pop()

    def switch(self):
        token = self.take('switch')
        self.take('(')
        value = self.promote(self.expression())
        self.take(')')
        self.take('{')
        self.labels += 1
        label = self.labels
        self.loops.append(('switch', label))
        self.scopes.append({})
        parts, kept, depth = [], self.out, self.depth       # parts: (labels, lines, ended)
        labels, seen = [], set()
        self.depth = 0
        while not self.accept('}'):
            fresh = False
            while self.peek() in ('case', 'default'):
                if self.take().text == 'default':
                    labels.append(None)
                else:
                    constant = self.constant()
                    if constant in seen:
                        self.fail(f'the case {constant} twice', token)
                    seen.add(constant)
                    labels.append(constant)
                self.take(':')
                fresh = True
            if fresh:
                parts.append([labels, [], False])
                labels = []
                if self.peek() == '}':
                    continue
            if not parts:
                self.fail('a statement before the first case')
            self.out = []
            ended = self.statement()
            parts[-1][1] += self.out
            parts[-1][2] = ended
        self.out, self.depth = kept, depth
        self.scopes.pop()
        self.loops.pop()
        marker = f'BREAK#{label}'
        # a part that runs on into the next takes its lines too
        for index in range(len(parts) - 2, -1, -1):
            if not parts[index][2]:
                parts[index][1] = parts[index][1] + parts[index + 1][1]
                parts[index][2] = parts[index + 1][2]
        wrapped = False
        for part in parts:
            if part[1] and part[1][-1] == marker:
                part[1] = part[1][:-1]
            wrapped = wrapped or any(line.lstrip('\t') == marker for line in part[1])
        base, table = self.depth, {}
        default = None
        for index, part in enumerate(parts):
            for each in part[0]:
                if each is None:
                    default = index
                else:
                    table[each] = index
        chosen = f's_{label}'
        going = f'c_{label}'
        continues = wrapped and any(line.lstrip('\t').startswith('CONTINUE#') for part in parts for line in part[1])
        self.program.used[f'K_{self.path.stem}_{label}'] = table
        name = f'K_{re.sub(r"[^A-Za-z0-9]", "_", self.path.stem)}_{label}'
        self.program.used.pop(f'K_{self.path.stem}_{label}')
        self.program.used[name] = table
        self.emit(f'{chosen} = {name}.get({value.code}, {default if default is not None else -1})')
        if continues:
            self.emit(f'{going} = 0')
        if wrapped:
            self.emit('while True:')
            self.depth += 1
        target = None

        def write(low, high):
            nonlocal target
            if high - low == 1:
                lines = parts[low][1] or ['pass']
                for line in lines:
                    bare = line.lstrip('\t')
                    tabs = '\t' * (self.depth + len(line) - len(bare))
                    if bare == marker:
                        self.out.append(tabs + 'break')
                    elif wrapped and bare.startswith('CONTINUE#'):
                        target = bare
                        self.out += [tabs + f'{going} = 1', tabs + 'break']
                    else:
                        self.out.append(tabs + bare)
                return
            middle = (low + high) // 2
            self.emit(f'if {chosen} < {middle}:')
            self.depth += 1
            write(low, middle)
            self.depth -= 1
            self.emit('else:')
            self.depth += 1
            write(middle, high)
            self.depth -= 1

        if parts:
            if default is None:
                self.emit(f'if {chosen} >= 0:')
                self.depth += 1
            write(0, len(parts))
            if default is None:
                self.depth -= 1
        if wrapped:
            self.emit('break')
            self.depth -= 1
        if target:
            self.emit(f'if {going}:')
            self.out.append('\t' * (self.depth + 1) + target)
        assert self.depth == base

    def expression_statement(self, comma=False):
        while True:
            value = self.assignment(statement=True)
            if value is not None:
                self.emit(value.code)
            if not self.accept(','):
                break

    # ---- expressions ----

    def truth(self, value):
        if value.type.kind == 'struct':
            self.fail('a structure as a condition')
        return value.code

    def expression(self):
        value = self.assignment()
        while self.accept(','):
            right = self.assignment()
            value = Value(f'({value.code}, {right.code})[1]', right.type, right.low, right.high)
        return value

    def promote(self, value):
        if value.type.kind == 'bool' or value.type.kind == 'int' and value.type.size < 4:
            return Value(value.code, S32, value.low, value.high)
        if value.type.kind == 'array':
            return Value(value.code, pointer(value.type.to))
        if value.type.kind == 'func':
            return Value(value.code, pointer(value.type))
        return value

    def common(self, left, right):
        if left.type.kind not in INTEGERS or right.type.kind not in INTEGERS:
            self.fail(f'{left.type} and {right.type} in one operation')
        size = max(left.type.size, right.type.size, 4)
        signed = left.type.signed and right.type.signed
        if left.type.signed != right.type.signed:
            unsigned = right.type if left.type.signed else left.type
            other = left.type if left.type.signed else right.type
            signed = other.size > unsigned.size
        return {(4, True): S32, (4, False): U32, (8, True): S64, (8, False): U64}[size, signed]

    def fitted(self, code, type_, low, high):
        """A value of arithmetic in a type: unsigned wraps; signed has to fit"""
        if low >= type_.low and high <= type_.high:
            return Value(f'({code})', type_, low, high)
        if type_.signed:
            if self.program.checked:
                return Value(f'ck_fits({code}, {type_.size})', type_)
            return Value(f'({code})', type_)
        return Value(f'(({code}) & {type_.high})', type_)

    def convert(self, value, type_, explicit=False):
        """A value kept in a type (an assignment's, a cast's)"""
        if type_.kind == 'void':
            return Value(value.code, VOID)
        if type_.kind == 'struct':
            if value.type is not type_:
                self.fail(f'{value.type} where {type_} goes')
            return value
        value = self.promote(value)
        if value.type.kind == 'void':
            self.fail('the value of a function that gives none')
        if type_.kind == 'ptr':
            if value.type.kind == 'ptr':
                to, given = type_.to, value.type.to
                if not explicit and to.kind != 'void' and given.kind != 'void' and to is not given \
                        and not (to.kind == given.kind != 'struct'
                                 and (to.kind != 'int' or same_shape(to, given))):
                    self.fail(f'a pointer to {given} where one to {to} goes')
                return Value(value.code, type_)
            if not explicit and value.constant != 0:
                self.fail(f'{value.type} where a pointer goes')
            return Value(value.code, type_)
        if type_.kind == 'bool':
            if value.constant is not None:
                return number(1 if value.constant else 0, BOOL)
            if value.low == 0 and value.high == 1:
                return Value(value.code, BOOL)
            return Value(f'(1 if {value.code} else 0)', BOOL)
        if value.type.kind == 'ptr':
            if not explicit:
                self.fail(f'a pointer where {type_} goes')
            return Value(f'({value.code} & {type_.high})' if type_.size < 4 else value.code, type_)
        if value.constant is not None:
            constant = value.constant & (1 << 8 * type_.size) - 1
            if type_.signed and constant > type_.high:
                constant -= 1 << 8 * type_.size
            return number(constant, type_)
        if value.low >= type_.low and value.high <= type_.high:
            return Value(value.code, type_, value.low, value.high)
        if type_.signed:
            half = type_.high + 1
            return Value(f'((({value.code}) & {2 * half - 1} ^ {half}) - {half})', type_)
        return Value(f'({value.code} & {type_.high})', type_)

    def set_place(self, target, value, statement):
        """target = value: its Python, a statement or an expression"""
        type_ = target.type
        value = self.convert(value, type_)
        if type_.kind == 'struct':
            return Value(f'copy({target.place}, {value.code}, {type_.size})', type_, place=target.place)
        if target.local:
            if statement:
                self.emit(f'{target.local} = {value.code}')
                return None
            return Value(f'({target.local} := {value.code})', type_, value.low, value.high)
        if target.place is None:
            self.fail('a value nothing can be put in')
        if statement:
            self.emit(self.program.store(type_, target.place, value.code, True))
            return None
        return Value(f'put({target.place}, {value.code}, {type_.size})', type_, value.low, value.high)

    def assignment(self, statement=False):
        start = self.at
        left = self.conditional()
        text = self.peek()
        if text == '=':
            self.take()
            return self.set_place(left, self.assignment(), statement)
        if text in ('+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='):
            self.take()
            right = self.assignment()
            left = self.steady(left)
            return self.set_place(left, self.binary(text[:-1], left, right), statement)
        if statement and left.local is None and left.place is None and self.change is not None \
                and self.change[0] == self.at and self.change[1] == start:
            # x++ on its own
            return self.set_place(self.change[2], self.change[3], True)
        return left

    change = None

    def steady(self, target):
        """A place read and written: its address worked out once when it has a call in it"""
        if target.place and ('f_' in target.place or ':=' in target.place or 'put(' in target.place):
            self.labels += 1
            name = f'p_{self.labels}'
            self.emit(f'{name} = {target.place}')
            return Value(self.program.load(target.type, name), target.type, place=name)
        return target

    def conditional(self):
        condition = self.logical_or()
        if not self.accept('?'):
            return condition
        first = self.expression()
        self.take(':')
        second = self.conditional()
        first, second = self.promote(first), self.promote(second)
        if condition.constant is not None and first.constant is not None and second.constant is not None:
            type_ = self.common(first, second)
            return self.convert(first if condition.constant else second, type_)
        if first.type.kind in INTEGERS and second.type.kind in INTEGERS:
            type_ = self.common(first, second)
            first, second = self.convert(first, type_), self.convert(second, type_)
            return Value(f'({first.code} if {condition.code} else {second.code})', type_, min(first.low, second.low),
                         max(first.high, second.high))
        type_ = first.type if first.type.kind == 'ptr' and first.type.to.kind != 'void' or second.constant == 0 \
            else second.type
        return Value(f'({first.code} if {condition.code} else {second.code})', type_)

    def logical_or(self):
        left = self.logical_and()
        while self.accept('||'):
            right = self.logical_and()
            if left.constant is not None and right.constant is not None:
                left = number(1 if left.constant or right.constant else 0)
            else:
                left = Value(f'(1 if {left.code} or {right.code} else 0)', S32, 0, 1)
        return left

    def logical_and(self):
        left = self.operators(0)
        while self.accept('&&'):
            right = self.operators(0)
            if left.constant is not None and right.constant is not None:
                left = number(1 if left.constant and right.constant else 0)
            else:
                left = Value(f'(1 if {left.code} and {right.code} else 0)', S32, 0, 1)
        return left

    LEVELS = [('|',), ('^',), ('&',), ('==', '!='), ('<', '>', '<=', '>='), ('<<', '>>'), ('+', '-'), ('*', '/', '%')]

    def operators(self, level):
        if level == len(self.LEVELS):
            return self.cast()
        left = self.operators(level + 1)
        while self.peek() in self.LEVELS[level]:
            operator = self.take().text
            left = self.binary(operator, left, self.operators(level + 1))
        return left

    def binary(self, operator, left, right):
        left, right = self.promote(left), self.promote(right)
        for each in (left, right):
            if each.type.kind in ('struct', 'void'):
                self.fail(f'{each.type} in an operation')
        pointers = (left.type.kind == 'ptr') + (right.type.kind == 'ptr')
        if pointers:
            if operator in ('==', '!=', '<', '>', '<=', '>='):
                if pointers == 1 and (left if right.type.kind == 'ptr' else right).constant != 0:
                    self.fail('a pointer compared with an integer')
                return Value(f'({left.code} {operator} {right.code})', S32, 0, 1)
            if operator == '-' and pointers == 2:
                return Value(f'(({left.code} - {right.code}) // {left.type.to.size})', S32)
            if operator == '+' and right.type.kind == 'ptr':
                left, right = right, left
            if operator not in ('+', '-') or right.type.kind == 'ptr':
                self.fail(f'{operator} on a pointer')
            size = left.type.to.size
            if right.constant is not None:
                offset = right.constant * size * (1 if operator == '+' else -1)
                return Value(f'({left.code} + {offset})' if offset else left.code, left.type)
            scaled = right.code if size == 1 else f'{right.code} * {size}'
            return Value(f'({left.code} {operator} {scaled})', left.type)
        if operator in ('<<', '>>'):
            type_ = left.type
        else:
            type_ = self.common(left, right)
            left, right = self.convert(left, type_), self.convert(right, type_)
        a, b = left.constant, right.constant
        if a is not None and b is not None:
            if operator in ('/', '%') and b == 0:
                self.fail('a division by 0')
            result = {'+': lambda: a + b, '-': lambda: a - b, '*': lambda: a * b, '/': lambda: int_div(a, b),
                      '%': lambda: a - int_div(a, b) * b, '&': lambda: a & b, '|': lambda: a | b,
                      '^': lambda: a ^ b, '<<': lambda: a << b, '>>': lambda: a >> b, '==': lambda: int(a == b),
                      '!=': lambda: int(a != b), '<': lambda: int(a < b), '>': lambda: int(a > b),
                      '<=': lambda: int(a <= b), '>=': lambda: int(a >= b)}[operator]()
            if operator in ('==', '!=', '<', '>', '<=', '>='):
                return number(result)
            if type_.signed and not type_.low <= result <= type_.high:
                self.fail(f'a constant that does not fit in {type_}')
            return number(result & type_.high if not type_.signed else result, type_)
        text = f'{left.code} {operator} {right.code}'
        if operator in ('==', '!=', '<', '>', '<=', '>='):
            return Value(f'({text})', S32, 0, 1)
        if operator == '+':
            return self.fitted(text, type_, left.low + right.low, left.high + right.high)
        if operator == '-':
            return self.fitted(text, type_, left.low - right.high, left.high - right.low)
        if operator == '*':
            corners = [x * y for x in (left.low, left.high) for y in (right.low, right.high)]
            return self.fitted(text, type_, min(corners), max(corners))
        if operator in ('/', '%'):
            if left.low >= 0 and right.low >= 0:
                high = left.high if operator == '/' else min(left.high, max(right.high - 1, 0))
                return Value(f'({left.code} {"//" if operator == "/" else "%"} {right.code})', type_, 0, high)
            return Value(f'{"int_div" if operator == "/" else "int_mod"}({left.code}, {right.code})', type_)
        if operator == '<<':
            if right.low < 0 or right.high > 63:
                if self.program.checked:
                    return self.fitted(f'{left.code} << ck_shift({right.code}, {type_.size})', type_, type_.low - 1,
                                       type_.high + 1)
                return self.fitted(text, type_, type_.low - 1, type_.high + 1)
            return self.fitted(text, type_, min(left.low << right.high, left.low),
                               max(left.high << right.high, left.high))
        if operator == '>>':
            if right.low < 0 or right.high > 63:
                shift = f'ck_shift({right.code}, {type_.size})' if self.program.checked else right.code
                return Value(f'({left.code} >> {shift})', type_, min(left.low, 0), max(left.high, 0))
            return Value(f'({text})', type_, min(left.low >> right.low, left.low >> right.high),
                         max(left.high >> right.low, left.high >> right.high))
        # & | ^
        if left.low >= 0 and right.low >= 0:
            bits = max(left.high, right.high).bit_length()
            high = min(left.high, right.high) if operator == '&' else (1 << bits) - 1
            return Value(f'({text})', type_, 0, high)
        if operator == '&' and (left.low >= 0 or right.low >= 0):
            return Value(f'({text})', type_, 0, left.high if left.low >= 0 else right.high)
        return Value(f'({text})', type_)

    def cast(self):
        if self.peek() == '(' and self.starts_type(1):
            self.take('(')
            type_ = self.type_name()
            self.take(')')
            if self.peek() == '{':
                self.fail('a compound literal is not in what this runs')
            value = self.cast()
            if type_.kind == 'void':
                return Value(value.code, VOID)
            return self.convert(value, type_, explicit=True)
        return self.unary()

    def unary(self):
        text = self.peek()
        start = self.at
        if text in ('++', '--'):
            self.take()
            target = self.steady(self.unary())
            step = self.binary(text[0], target, number(1))
            result = self.set_place(target, step, False)
            self.change = (self.at, start, target, step)
            return Value(result.code, result.type, result.low, result.high)
        if text == '&':
            self.take()
            value = self.cast()
            if value.type.kind == 'func':
                return Value(value.code, pointer(value.type))
            if value.place is None:
                self.fail('the address of what has none')
            return Value(value.place, pointer(value.type))
        if text == '*':
            self.take()
            value = self.promote(self.cast())
            return self.at_place(value)
        if text in ('-', '+', '~', '!'):
            self.take()
            value = self.promote(self.cast())
            if text == '!':
                if value.constant is not None:
                    return number(0 if value.constant else 1)
                return Value(f'(0 if {value.code} else 1)', S32, 0, 1)
            if value.type.kind not in INTEGERS:
                self.fail(f'{text} on {value.type}')
            if text == '+':
                return value
            if value.constant is not None:
                result = -value.constant if text == '-' else ~value.constant
                return number(result & value.type.high if not value.type.signed else result, value.type)
            if text == '-':
                return self.fitted(f'-{value.code}', value.type, -value.high, -value.low)
            return self.fitted(f'~{value.code}', value.type, ~value.high, ~value.low)
        if text == 'offsetof':
            self.take()
            self.take('(')
            type_, offset = self.type_name(), 0
            self.take(',')
            while not self.accept(')'):
                inside, type_ = type_.fields[self.take().text]
                offset += inside
                while self.accept('['):
                    index = self.conditional()
                    if index.constant is None or type_.kind != 'array':
                        self.fail("an element that offsetof cannot say")
                    self.take(']')
                    offset, type_ = offset + index.constant * type_.to.size, type_.to
                self.accept('.')
            return number(offset, U32)
        if text == 'sizeof':
            self.take()
            if self.peek() == '(' and self.starts_type(1):
                self.take('(')
                type_ = self.type_name()
                self.take(')')
            else:
                type_ = self.unary().type
            if type_.kind == 'array' and type_.count is None or type_.size == 0:
                self.fail(f'{type_} has no size here')
            return number(type_.size, U32)
        return self.postfix()

    def at_place(self, value):
        """What a pointer points at"""
        if value.type.kind != 'ptr':
            self.fail(f'{value.type} is no pointer')
        type_ = value.type.to
        if type_.kind == 'func':
            return Value(value.code, type_)
        if type_.kind == 'void' or type_.kind == 'struct' and type_.fields is None:
            if type_.kind == 'void':
                self.fail('what a void pointer points at')
        return Value(self.program.load(type_, value.code), type_, place=value.code)

    def postfix(self):
        start = self.at
        value = self.primary()
        while True:
            text = self.peek()
            if text == '[':
                self.take()
                index = self.expression()
                self.take(']')
                count = value.type.count if value.type.kind == 'array' else None
                if count is not None and index.constant is not None and not 0 <= index.constant < count:
                    self.fail(f'[{index.constant}] in an array of {count}')
                if self.program.checked and count is not None and index.constant is None:
                    index = Value(f'ck_index({index.code}, {count})', index.type, index.low, index.high)
                value = self.at_place(self.binary('+', value, index))
            elif text in ('.', '->'):
                self.take()
                name = self.take().text
                if text == '->':
                    value = self.at_place(self.promote(value))
                if value.type.kind != 'struct' or value.type.fields is None:
                    self.fail(f'{value.type} has no members here (.{name})')
                if name not in value.type.fields:
                    self.fail(f'{value.type} has no member {name}')
                offset, type_ = value.type.fields[name]
                place = f'({value.place} + {offset})' if offset else value.place
                value = Value(self.program.load(type_, place), type_, place=place)
            elif text == '(':
                value = self.call(value, start)
            elif text in ('++', '--'):
                self.take()
                target = self.steady(value)
                step = self.binary(text[0], target, number(1))
                after = self.set_place(target, step, False)
                back = self.binary('-' if text == '++' else '+', Value(after.code, target.type), number(1))
                self.change = (self.at, start, target, step)
                value = self.convert(back, target.type, explicit=True)
            else:
                return value

    def call(self, value, start):
        self.take('(')
        type_ = value.type.to if value.type.kind == 'ptr' else value.type
        if type_.kind != 'func':
            self.fail(f'{value.type} is no function')
        arguments = []
        while not self.accept(')'):
            given = self.assignment()
            if len(arguments) < len(type_.params):
                given = self.convert(given, type_.params[len(arguments)])
            elif not type_.variadic:
                self.fail(f'too many arguments ({value.code})', self.tokens[start])
            else:
                given = self.promote(given)
            arguments.append(given.code)
            if not self.accept(','):
                self.take(')')
                break
        if len(arguments) < len(type_.params):
            self.fail(f'{len(arguments)} arguments of {len(type_.params)} ({value.code})', self.tokens[start])
        name = value.local if value.type.kind == 'func' else None
        if name and name in self.program.ignore:
            return Value('None', VOID)
        code = f'f_{name}' if name else f'FUNCTIONS[{value.code}]'
        return Value(f'{code}({", ".join(arguments)})', type_.ret)

    def primary(self):
        token = self.take()
        if token.kind == 'number':
            text = token.text.rstrip('uUlL')
            suffix = token.text[len(text):].lower()
            value = int(text, 16) if text[:2].lower() == '0x' else int(text, 8) if text[0] == '0' and len(text) > 1 \
                else int(text)
            hexadecimal = text[0] == '0' and len(text) > 1
            size = 8 if 'll' in suffix else 4
            for type_ in (S32, U32, S64, U64):
                if type_.size >= size and value <= type_.high and ('u' in suffix) <= (not type_.signed) \
                        and (type_.signed or 'u' in suffix or hexadecimal):
                    return number(value, type_)
            self.fail('a number too big', token)
        if token.kind == 'char':
            text = token.text[1:-1]
            return number(ord(text) if text[0] != '\\' else ESCAPES[text[1]])
        if token.kind == 'string':
            self.at -= 1
            text = self.string_bytes()
            place = self.program.allocate(len(text), 1)
            self.program.data[place] = text
            return Value(str(place), array(S8, len(text)), place=str(place))
        if token.text == '(':
            value = self.expression()
            self.take(')')
            return value
        if token.kind == 'float':
            self.fail('floating point is not in what this runs', token)
        if token.kind != 'name':
            self.fail('an expression was expected', token)
        if token.text == 'va_start':
            # (a va_list is a number: the arguments are the module's to keep)
            self.take('(')
            list_ = self.look_up(self.take().text)
            if not list_ or not list_[3] or not self.function.variadic:
                self.fail('a va_start this does not know', token)
            self.take(',')
            self.take()
            self.take(')')
            return Value(f'({list_[3]} := keep(given))', U32)
        found = self.look_up(token.text)
        if found is None:
            mangled = self.mangled(token.text)
            type_ = self.program.functions.get(mangled) or self.library(token.text)
            if type_ is None:
                self.fail(f'nothing declares {token.text}', token)
            return Value(f'@()'.replace('()', f'()' + mangled) + '@', type_, local=mangled)
        if found[0] == 'enum':
            return number(found[1])
        _, type_, place, local = found
        if place is not None:
            return Value(self.program.load(type_, place), type_, place=place)
        return Value(local, type_, local=local)

    LIBRARY = {
        'memcpy': 'void *(void *, const void *, size_t)', 'memmove': 'void *(void *, const void *, size_t)',
        'memset': 'void *(void *, int, size_t)', 'memcmp': 'int(const void *, const void *, size_t)',
        'memchr': 'void *(const void *, int, size_t)', 'strlen': 'size_t(const char *)',
        'strcmp': 'int(const char *, const char *)', 'strncmp': 'int(const char *, const char *, size_t)',
        'strchr': 'char *(const char *, int)', 'strtoul': 'unsigned long(const char *, char **, int)',
        'strspn': 'size_t(const char *, const char *)', 'strcspn': 'size_t(const char *, const char *)',
        'isspace': 'int(int)', 'isdigit': 'int(int)', 'isxdigit': 'int(int)', 'isalnum': 'int(int)',
        'strtol': 'long(const char *, char **, int)', 'strrchr': 'char *(const char *, int)',
        'malloc': 'void *(size_t)', 'calloc': 'void *(size_t, size_t)', 'realloc': 'void *(void *, size_t)',
        'free': 'void(void *)', 'snprintf': 'int(char *, size_t, const char *, ...)',
        'vsnprintf': 'int(char *, size_t, const char *, va_list)', 'va_end': 'void(va_list)',
        'qsort': 'void(void *, size_t, size_t, int (*)(const void *, const void *))',
        'bsearch': 'void *(const void *, const void *, size_t, size_t, int (*)(const void *, const void *))',
        '__builtin_unreachable': 'void(void)',
        'fprintf': 'int(FILE *, const char *, ...)', 'exit': 'void(int)',
        'fopen': 'FILE *(const char *, const char *)', 'fclose': 'int(FILE *)',
        'fgets': 'char *(char *, int, FILE *)',
        'fread': 'size_t(void *, size_t, size_t, FILE *)', 'fseek': 'int(FILE *, long, int)', 'ftell': 'long(FILE *)',
    }

    def library(self, name):
        """The C library's functions this gives, by their prototypes"""
        text = self.LIBRARY.get(name)
        if text is None:
            return None
        if name not in self.program.functions:
            result, parameters = text.split('(', 1)
            other = File.__new__(File)
            other.program, other.path, other.macros = self.program, Path('library'), {}
            other.scopes, other.at, other.function, other.statics = [{}], 0, None, {}
            other.tokens = self.scan(f'{result} {name}({parameters};', 'library')
            base, _ = other.specifiers()
            _, type_ = other.declarator(base)
            self.program.functions[name] = type_
        return self.program.functions[name]


def int_div(a, b):
    quotient = abs(a) // abs(b)
    return -quotient if (a < 0) != (b < 0) else quotient


def int_mod(a, b):
    return a - int_div(a, b) * b


class Module:
    """The linked program: its memory, its functions"""

    def __init__(self, program, memory):
        self.program = program
        self.M = M = bytearray(memory)
        self.order = 'big' if program.big_endian else 'little'
        view = memoryview(M)
        self.names = {}
        self.kept = []                      # the va_lists' arguments
        self.opened = {}                    # FILE * -> the file
        self.stack = [memory - 0x40000]
        self.heap = None
        functions = sorted(set(program.functions) | set(program.host))
        self.function_places = {name: 0x100 + 4 * index for index, name in enumerate(functions)}
        if 0x100 + 4 * len(functions) > 0x1000:
            offset = program.allocate(4 * len(functions), 4)
            self.function_places = {name: offset + 4 * index for index, name in enumerate(functions)}
        space = self.space = {
            'M': M, 'HM': view.cast('H'), 'hM': view.cast('h'), 'IM': view.cast('I'), 'iM': view.cast('i'),
            'QM': view.cast('Q'), 'qM': view.cast('q'), 'STACK': self.stack, 'int_div': int_div, 'int_mod': int_mod,
            'FUNCTIONS': {}, 'clear': self.clear, 'copy': self.copy, 'put': self.put,
            'keep': self.keep, 'Goto': Goto,
            'store_big': self.store, 'store_little': self.store, 'ck_load': self.checked_load,
            'ck_store': self.checked_store, 'ck_fits': checked_fits, 'ck_index': checked_index,
            'ck_shift': checked_shift, **program.used}
        for name in File.LIBRARY:
            space[f'f_{name}'] = getattr(self, name.replace('__builtin_', ''))
        for name, function in program.host.items():
            space[f'f_{name}'] = function
        self.source = self.resolve('\n'.join(program.lines))
        self.heap = (program.next_place + 0xFFFF) & ~0xFFFF
        code = compile(self.source, 'c_model', 'exec')
        exec(code, space)
        for name in program.host:
            space[f'f_{name}'] = program.host[name]
        used = {name[2:] for name in self.names_used(code) if name.startswith('f_')}
        missing = sorted(name for name in used if f'f_{name}' not in space)
        if missing:
            raise CError('nothing defines ' + ', '.join(missing))
        for name, place in self.function_places.items():
            if f'f_{name}' in space:
                space['FUNCTIONS'][place] = space[f'f_{name}']
        for place, image in program.data.items():
            M[place:place + len(image)] = image
        for place, type_, text, where in program.relocations:
            # (this file's own translation of a constant expression of the repository's C)
            value = eval(self.resolve(text), space)
            M[place:place + type_.size] = (value & (1 << 8 * type_.size) - 1).to_bytes(type_.size, self.order)

    @staticmethod
    def names_used(code):
        found, waiting = set(), [code]
        while waiting:
            each = waiting.pop()
            found.update(each.co_names)
            waiting += [inside for inside in each.co_consts if hasattr(inside, 'co_names')]
        return found

    def resolve(self, text):
        def one(match):
            name = match.group(1)
            if name.startswith('()'):
                return str(self.function_places[name[2:]])
            if name not in self.program.places:
                raise CError(f'nothing defines {name}')
            return str(self.program.places[name])
        return re.sub(r'@((?:\(\))?\w+)@', one, text)

    # ---- for the checks ----

    def call(self, name, *arguments):
        return self.space[f'f_{name}'](*arguments)

    def hook(self, name, wrapper):
        """Puts wrapper(the function) in a function's place"""
        self.space[f'f_{name}'] = wrapped = wrapper(self.space[f'f_{name}'])
        self.space['FUNCTIONS'][self.function_places[name]] = wrapped

    def address(self, name):
        return self.program.places[name]

    def type(self, name):
        return self.program.typedefs.get(name) or self.program.structs[name]

    def field(self, type_name, path):
        """A member's offset, size and sign ('a.b[2].c')"""
        type_, offset = self.type(type_name), 0
        for part in re.findall(r'\w+|\[\d+\]', path):
            if part[0] == '[':
                type_ = type_.to
                offset += int(part[1:-1]) * type_.size
            else:
                inside, type_ = type_.fields[part]
                offset += inside
        return offset, type_.size, type_.signed

    def get(self, place, field):
        offset, size, signed = field
        return int.from_bytes(self.M[place + offset:place + offset + size], self.order, signed=signed)

    def set(self, place, field, value):
        offset, size, signed = field
        self.M[place + offset:place + offset + size] = value.to_bytes(size, self.order, signed=signed)

    def text(self, place):
        return self.M[place:self.M.index(0, place)].decode('utf-8', 'replace')

    def new(self, data):
        """Bytes put in the heap: their place"""
        place = self.malloc(len(data))
        self.M[place:place + len(data)] = data
        return place

    # ---- the accesses' helpers, and the C library's ----

    def store(self, place, value, size):
        self.M[place:place + size] = value.to_bytes(size, self.order)

    def put(self, place, value, size):
        self.M[place:place + size] = (value & (1 << 8 * size) - 1).to_bytes(size, self.order)
        return value

    def clear(self, place, size):
        self.M[place:place + size] = bytes(size)

    def copy(self, place, source, size):
        self.M[place:place + size] = self.M[source:source + size]
        return place

    def checked_load(self, place, size, signed):
        if place < 0x1000 or place & (size - 1) and not self.program.unaligned:
            raise CError(f'a read of {size} bytes at {place:X}')
        return int.from_bytes(self.M[place:place + size], self.order, signed=signed)

    def checked_store(self, place, value, size):
        if place < 0x1000 or place & (size - 1) and not self.program.unaligned:
            raise CError(f'a write of {size} bytes at {place:X}')
        self.M[place:place + size] = value.to_bytes(size, self.order)

    def malloc(self, size):
        place = self.heap
        self.heap = (self.heap + size + 15) & ~7
        if self.heap > len(self.M) - 0x40000:
            raise CError('no memory left')
        return place

    def calloc(self, count, size):
        return self.malloc(count * size)

    def realloc(self, place, size):
        fresh = self.malloc(size)
        if place:
            self.M[fresh:fresh + size] = self.M[place:place + size]
        return fresh

    def free(self, place):
        pass

    def memcpy(self, place, source, size):
        return self.copy(place, source, size)

    memmove = memcpy

    def memset(self, place, value, size):
        self.M[place:place + size] = bytes([value & 0xFF]) * size
        return place

    def memcmp(self, a, b, size):
        first, second = self.M[a:a + size], self.M[b:b + size]
        return (first > second) - (first < second)

    def memchr(self, place, value, size):
        found = self.M.find(bytes([value & 0xFF]), place, place + size)
        return 0 if found < 0 else found

    def strlen(self, place):
        return self.M.index(0, place) - place

    def strcmp(self, a, b):
        first, second = self.M[a:a + self.strlen(a)], self.M[b:b + self.strlen(b)]
        return (first > second) - (first < second)

    def strncmp(self, a, b, size):
        first, second = self.M[a:a + min(self.strlen(a), size)], self.M[b:b + min(self.strlen(b), size)]
        return (first > second) - (first < second)

    def snprintf(self, place, size, form, *arguments):
        waiting = list(arguments)

        def one(match):
            flags, kind = match.group(1), match.group(3)
            if kind == '%':
                return '%'
            value = waiting.pop(0)
            return f'%{flags}s' % self.text(value) if kind == 's' else f'%{flags}{"d" if kind in "iu" else kind}' % value
        text = re.sub(r'%([-0-9.]*)(ll|l|z|h)?([a-zA-Z%])', one, self.text(form)).encode('utf-8')
        if size:
            kept = text[:size - 1] + b'\0'
            self.M[place:place + len(kept)] = kept
        return len(text)

    def strchr(self, place, value):
        found = self.M.find(value, place, self.M.index(0, place) + 1)
        return found if found >= 0 else 0

    def strspn(self, place, kept):
        text, kept = self.M[place:self.M.index(0, place)], self.M[kept:self.M.index(0, kept)]
        return len(text) - len(text.lstrip(kept))

    def strcspn(self, place, ends):
        text, ends = self.M[place:self.M.index(0, place)], self.M[ends:self.M.index(0, ends)]
        return next((index for index, value in enumerate(text) if value in ends), len(text))

    def strtoul(self, place, end, base):
        match = re.match(r'\s*(?:0[xX])?([0-9a-fA-F]*)' if base == 16 else r'\s*(\d*)', self.text(place))
        if end:
            self.store(end, place + (match.end() if match.group(1) else 0), 4)
        return int(match.group(1) or '0', base)

    def isspace(self, value):
        return int(value in b' \t\r\n\v\f')

    def isdigit(self, value):
        return int(value in b'0123456789')

    def strtol(self, place, end, base):
        text = self.text(place).lstrip()
        if text[:1] not in ('-', '+'):
            return self.strtoul(place, end, base)
        value = self.strtoul(place + self.text(place).index(text[0]) + 1, end, base)
        return -value if text[0] == '-' else value

    def strrchr(self, place, value):
        found = self.M.rfind(value, place, self.M.index(0, place) + 1)
        return found if found >= 0 else 0

    def isalnum(self, value):
        return int(chr(value).isascii() and chr(value).isalnum())

    def isxdigit(self, value):
        return int(value in b'0123456789abcdefABCDEF')

    def keep(self, arguments):
        self.kept.append(arguments)
        return len(self.kept)

    def vsnprintf(self, place, size, form, arguments):
        return self.snprintf(place, size, form, *self.kept[arguments - 1])

    def va_end(self, arguments):
        pass

    def qsort(self, base, count, size, compare):
        M, function = self.M, self.space['FUNCTIONS'][compare]
        a, b = self.malloc(size), self.malloc(size)

        def order(first, second):
            M[a:a + size], M[b:b + size] = first, second
            return function(a, b)
        items = sorted((bytes(M[base + index * size:base + (index + 1) * size]) for index in range(count)),
                       key=functools.cmp_to_key(order))
        M[base:base + count * size] = b''.join(items)

    def bsearch(self, key, base, count, size, compare):
        function = self.space['FUNCTIONS'][compare]
        low, high = 0, count
        while low < high:
            middle = (low + high) // 2
            order = function(key, base + middle * size)
            if order == 0:
                return base + middle * size
            low, high = (low, middle) if order < 0 else (middle + 1, high)
        return 0

    def fprintf(self, file, form, *arguments):
        place = self.malloc(1024)
        self.snprintf(place, 1024, form, *arguments)
        print(self.text(place), file=sys.stderr, end='')
        return 0

    def unreachable(self):
        raise CError('a place the program says it does not reach')

    def exit(self, status):
        raise CError(f'the program ends: {status}')

    def fopen(self, path, mode):
        if self.text(mode) != 'rb':
            raise CError('a file is only read here')
        try:
            file = open(self.text(path), 'rb')
        except OSError:
            return 0
        place = self.malloc(4)
        self.opened[place] = file
        return place

    def fclose(self, file):
        self.opened.pop(file).close()
        return 0

    def fread(self, place, size, count, file):
        data = self.opened[file].read(size * count)
        self.M[place:place + len(data)] = data
        return len(data) // size if size else 0

    def fgets(self, place, size, file):
        line = self.opened[file].readline(size - 1)
        self.M[place:place + len(line) + 1] = line + bytes(1)
        return place if line else 0

    def fseek(self, file, offset, whence):
        self.opened[file].seek(offset, whence)
        return 0

    def ftell(self, file):
        return self.opened[file].tell()


def checked_fits(value, size):
    if not -(1 << 8 * size - 1) <= value < 1 << 8 * size - 1:
        raise CError(f'an int that overflows: {value}')
    return value


def checked_index(index, count):
    if not 0 <= index < count:
        raise CError(f'[{index}] in an array of {count}')
    return index


def checked_shift(shift, size):
    if not 0 <= shift < 8 * size:
        raise CError(f'a shift by {shift}')
    return shift
