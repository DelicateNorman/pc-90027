"""Exhaustive diagnostic on a translated small diamond with one test odd."""
from collections import Counter
from itertools import combinations, product

assert __debug__
def nb(z):
    return {z+1,z-1,z+1j,z-1j}

def subsets(X):
    for k in range(len(X)+1):
        for row in combinations(X,k):
            yield frozenset(row)

def flood(seed, area):
    found = {seed}
    while True:
        larger = found.union(*(nb(z)&area for z in found))
        if larger == found:
            return found
        found = larger

E = {x+y+(x-y)*1j for x,y in product(range(4),repeat=2)}
O = {x+y+1+(x-y)*1j for x,y in product(range(3),repeat=2)}
D = E|O
a,b = 3,4
frame = {x+y*1j for x,y in product(range(-1,8),range(-4,5))}
mass, num, sources = 0,0,0
group, targets = Counter(), {}
for X in subsets(E):
    free = {z for z in O if not nb(z)&X}
    if a in free:
        R = flood(a,free.union(*(nb(z) for z in free)))
        W = frozenset(frame - flood(-1,frame-R))
        assert W<=D and b in W
        cut = [(x,y) for x in W for y in nb(x)-W]
        H = {x for x,y in cut if x-y==1}
        assert len(cut)==4*len(H)
        forced = set()
        for x,y in cut:
            assert x in E and x not in X
            ext = nb(y)-W
            if len(ext)==1:
                assert ext<=X
                forced.update(ext)
        targets[W]=(len(H),len(forced))
    for Y in subsets(free):
        num+=1
        I=X|Y
        wt=19**len(I)*4**(len(D)-len(I))
        if not (nb(b)&Y):mass+=wt
        if a not in free:continue
        sources+=1
        group[W]+=wt
        J=(I-W)|{z+1 for z in I&W}|H
        assert J<=D and len(J)==len(I)+len(H) and forced<=J
        assert not any(nb(z)&J for z in J)
        assert not nb(b)&J
        assert (J-W)|{z-1 for z in (J&W)-H}==I
for W,total in group.items():
    h,k=targets[W]
    assert total*23**(h+k)<=mass*4**h*19**k
assert max(k for h,k in targets.values())>0
print(num,'sets;',sources,'sources;',len(group),'contours;',
      max(k for h,k in targets.values()),'max witnesses; PASS')
