"""Check ELF load alignment and process parameters before packaging."""
import struct
import sys
from pathlib import Path

def check(path):
    data = Path(path).read_bytes()
    assert data[:6] == b'\x7fELF\x02\x01'
    offset = struct.unpack_from('<Q', data, 32)[0]
    size, count = struct.unpack_from('<HH', data, 54)
    headers = [struct.unpack_from('<IIQQQQQQ', data, offset + i*size) for i in range(count)]
    loads = [header for header in headers if header[0] == 1]
    assert loads
    for _, _, off, address, _, length, memory, align in loads:
        assert length <= memory and off + length <= len(data)
        assert off % align == address % align, f'LOAD offset {off:#x}, address {address:#x}, alignment {align:#x}'
    param, = [h for h in headers if h[0] == 0x61000001]
    assert data[param[2]+8:param[2]+12] == b'ORBI'
    assert any(h[2] <= param[2] and param[2]+param[5] <= h[2]+h[5] and
               h[3]-h[2] == param[3]-param[2] for h in loads)
    print(path, 'OK', len(loads), 'load segments')

if __name__ == '__main__':
    check(sys.argv[1])
