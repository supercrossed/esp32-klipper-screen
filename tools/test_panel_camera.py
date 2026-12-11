"""Read-only integration check for the optional panel camera (standard library).

Enable the camera in Settings first. Example:
    python tools/test_panel_camera.py 192.0.2.10 --width 400 --height 320
Reads two simultaneous MJPEG streams plus independent snapshots/status. It does
not change camera settings or send printer commands.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import time
import urllib.request

LIMIT = 1024 * 1024

def jpeg_size(data):
    if not data.startswith(b'\xff\xd8') or not data.endswith(b'\xff\xd9'):
        raise AssertionError('Incomplete JPEG')
    i = 2
    while i < len(data):
        if data[i] != 255:
            raise AssertionError('Invalid JPEG marker')
        while data[i] == 255:
            i += 1
        marker = data[i]
        i += 1
        if marker in (0xD8, 0xD9) or 0xD0 <= marker <= 0xD7:
            continue
        size = int.from_bytes(data[i:i+2], 'big')
        if size < 2 or i + size > len(data):
            raise AssertionError('Invalid JPEG segment')
        if marker in (0xC0, 0xC1, 0xC2):
            return int.from_bytes(data[i+5:i+7], 'big'), int.from_bytes(data[i+3:i+5], 'big')
        i += size
    raise AssertionError('JPEG has no SOF dimensions')

def check_frame(data, expected):
    assert 0 < len(data) <= LIMIT
    assert jpeg_size(data) == expected, (jpeg_size(data), expected)

def read_exact(response, size):
    data = bytearray()
    while len(data) < size:
        part = response.read(size - len(data))
        if not part:
            raise AssertionError('Truncated MJPEG part')
        data.extend(part)
    return bytes(data)

def read_stream(url, expected, seconds):
    frames = 0
    start = time.monotonic()
    with urllib.request.urlopen(url, timeout=8) as response:
        assert 'multipart/x-mixed-replace' in response.headers['Content-Type']
        while time.monotonic() - start < seconds:
            line = response.readline(256)
            if not line:
                raise AssertionError('Stream ended unexpectedly')
            if line.strip() != b'--panel-frame':
                continue
            headers = {}
            while True:
                line = response.readline(256)
                if line in (b'\r\n', b'\n'):
                    break
                assert line and b':' in line, 'Malformed multipart headers'
                key, value = line.decode('ascii').split(':', 1)
                headers[key.lower()] = value.strip()
            assert headers['content-type'] == 'image/jpeg'
            size = int(headers['content-length'])
            assert 0 < size <= LIMIT
            check_frame(read_exact(response, size), expected)
            frames += 1
    assert frames >= 2, frames
    return {'frames': frames, 'seconds': round(time.monotonic() - start, 2)}

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('host')
    parser.add_argument('--width', type=int, default=400)
    parser.add_argument('--height', type=int, default=320)
    parser.add_argument('--seconds', type=float, default=8)
    args = parser.parse_args()
    expected = args.width, args.height
    base = f'http://{args.host}:8081'
    def status():
        with urllib.request.urlopen(base+'/status', timeout=8) as response:
            return json.load(response)
    before = status()
    assert before['state'] == 2, before
    with ThreadPoolExecutor(max_workers=2) as pool:
        jobs = [pool.submit(read_stream, f'http://{args.host}:8082/stream', expected, args.seconds) for _ in range(2)]
        for _ in range(3):
            with urllib.request.urlopen(base+'/snapshot.jpg', timeout=8) as response:
                assert response.headers['Content-Type'] == 'image/jpeg'
                check_frame(response.read(LIMIT+1), expected)
            assert status()['state'] == 2
        streams = [job.result() for job in jobs]
    after = status()
    assert after['frames'] > before['frames']
    print(json.dumps({'result': 'PASS', 'dimensions': expected, 'streams': streams, 'before': before, 'after': after}, indent=2))

if __name__ == '__main__':
    main()
