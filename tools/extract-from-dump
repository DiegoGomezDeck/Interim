#!/usr/bin/env python3

import sys

NAME            = 0o377
DATA            = 0o376
END             = 0o374
DATE            = 0o373
ATTRIBUTE_BYTES = 2
COUNT_BYTES     = 2
CHECKSUM_BYTES  = 2
DATE_BYTES      = 6


class Dump:
    def __init__(self, path):
        self.path = path
        with open(path, 'rb') as dump:
            self.stream = dump.read()

    def files(self):
        files = {}
        at    = 0
        while self.stream[at] != END:
            kind  = self.stream[at]
            start = at + 1
            if kind == NAME:
                start              += ATTRIBUTE_BYTES
                at                  = self.stream.index(0, start) + 1
                contents            = bytearray()
                name                = self.stream[start:at - 1].decode('latin-1')
                files[name.lower()] = contents
            elif kind == DATA:
                data = start + COUNT_BYTES + CHECKSUM_BYTES
                at   = data + int.from_bytes(self.stream[start:start + COUNT_BYTES], 'big')
                contents.extend(self.stream[data:at])
            elif kind == DATE:
                at = start + DATE_BYTES
            else:
                raise ValueError('%s has a block of type %o at byte %d' % (self.path, kind, at))
        return files

    def file_named(self, name):
        files = self.files()
        if name.lower() not in files:
            raise ValueError(self.path + ' has no ' + name)
        return files[name.lower()]


def main(dump, name, target):
    contents = Dump(dump).file_named(name)
    with open(target, 'wb') as file:
        file.write(contents)


if __name__ == '__main__':
    try:
        main(*sys.argv[1:])
    except ValueError as problem:
        sys.exit(str(problem))
