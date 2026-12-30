"""Validate framebuffer bytes from actual OpenGL output; stdlib only."""
from pathlib import Path
from collections import Counter
import sys

def read_ppm(path):
    with Path(path).open('rb') as f:
        assert f.readline().strip()==b'P6'
        w,h=map(int,f.readline().split())
        assert f.readline().strip()==b'255'
        pixels=f.read()
    assert (w,h)==(720,720)
    assert len(pixels)==w*h*3
    return Counter(zip(pixels[0::3],pixels[1::3],pixels[2::3]))

def near(colors, target, minimum=100):
    return sum(n for c,n in colors.items() if max(abs(a-b) for a,b in zip(c,target))<=3)>=minimum

line=read_ppm(sys.argv[1])
house=read_ppm(sys.argv[2])
assert near(line,(217,230,250)), 'rasterized shared pixels missing'
assert near(line,(250,74,110)), 'endpoint pixels missing'
assert near(house,(219,178,122),1000), 'house wall missing'
assert near(house,(181,48,59),1000), 'roof missing'
assert near(house,(82,163,99),1000), 'ground missing'
print('OpenGL framebuffer smoke checks passed: raster pixels, endpoints, wall, roof and ground.')
