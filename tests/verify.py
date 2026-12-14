"""What core_test wrote, read by Python's own zlib and gzip (and Pillow when it is there)."""
import gzip, struct, zlib

T = "/tmp/gmjobs_"
read = lambda n: open(T + n, "rb").read()
assert zlib.decompress(read("c0")) == read("p0")
assert gzip.decompress(read("c1")) == read("p1")
assert zlib.decompress(read("c2"), -15) == read("p2")
for k in "oa":
    png, p, idat = read(k + ".png"), 8, b""
    while p < len(png):
        n, = struct.unpack(">I", png[p:p + 4])
        assert zlib.crc32(png[p + 4:p + 8 + n]) == struct.unpack(">I", png[p + 8 + n:p + 12 + n])[0], "chunk crc"
        if png[p + 4:p + 8] == b"IDAT":
            idat += png[p + 8:p + 8 + n]
        p += 12 + n
    assert len(zlib.decompress(idat)) == 301 * (333 * (3 if k == "o" else 4) + 1)
    try:
        from PIL import Image
        assert Image.open(T + k + ".png").convert("RGBA").tobytes() == read(k + ".raw")
    except ImportError:
        print("no Pillow: pixels not compared")
print("python agrees: zlib, gzip, deflate, png")
