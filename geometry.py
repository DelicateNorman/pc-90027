"""Independent finite tests; no estimates from these tests enter the theorem."""
from collections import Counter, defaultdict
from itertools import product
from fractions import Fraction as F

assert __debug__
for b, k in [(-1,7105100),(0,6457777),(2,5334686)]:
    assert F(k-1,10**7)**4 < F(4,23)*F(19,23)**(2*b) <= F(k,10**7)**4

dirs = [1, 1j, -1, -1j]
def star(z):
    return {z+d for d in dirs}

def component(v, region):
    found = {v}
    todo = [v]
    while todo:
        new = (star(todo.pop()) & region) - found
        todo.extend(new)
        found.update(new)
    return found

def norm(v):
    return int(abs(v.real) + abs(v.imag))

def odd(v):
    return norm(v)%2 == 1

counts = Counter()
def test(seeds):
    assert all(map(odd, seeds))
    region = seeds.union(*(star(v) for v in seeds))
    if region != component(next(iter(seeds)), region):
        return
    n = max(map(norm, region))
    assert n%2 == 0
    # Flood around the actual sites, filling every finite hole.
    box = {x+y*1j for x,y in product(range(-n-1,n+2),repeat=2)}
    W = box - component(-n-1, box-region)
    cut = {u+v:(u,v) for u in W for v in star(u)-W}  # doubled midpoints
    assert all(not odd(u) and odd(v) for u,v in cut.values())
    assert max(map(norm,W)) <= n
    assert {sum(v-u == d for u,v in cut.values()) for d in dirs} == {len(cut)//4}
    # Directly count all neighbors in the midpoint graph and orient the walk.
    outgoing = {}
    for z,(u,v) in cut.items():
        near = [(1+1j)*d for d in dirs if z+(1+1j)*d in cut]
        assert len(near)==2
        step, = [r for r in near if ((v-u)/r).imag>0]
        outgoing[z] = step
    root = next(iter(cut))
    z = root
    steps, letters = [], []
    for _ in cut:
        u,v = cut[z]
        r = outgoing[z]
        z += r
        a,b = cut[z]
        assert (u==a) != (v==b)
        steps.append(r)
        letters.append('I' if u==a else 'O')
        if z==root:break
    assert len(steps)==len(cut) and z==root
    for i,r in enumerate(steps):
        ratio = r / steps[i-1]
        assert ratio == {'II':-1j,'OO':1j,'IO':1,'OI':1}[letters[i-1]+letters[i]]
    word = ''.join(letters)
    def occurrences(s):
        return sum((word+word[:5]).startswith(s,i) for i in range(len(word)))
    assert not occurrences('III') and not occurrences('OOO')
    T,A,B = map(occurrences,['OO','OOIOO','IIOOII'])
    arms = defaultdict(set)
    for v in {v for u,v in cut.values()}:
        choices = star(v)-W
        if len(choices)==1:
            w, = choices
            assert norm(w)<=n
            arms[w].add(v-w)
    assert T==sum(map(len,arms.values()))
    assert 2*len(arms)>=2*(T-A)-B
    counts['connected'] += 1
    counts['hole'] += W != region
    counts['A necessary'] += 2*len(arms)<2*T-B
    counts['B necessary'] += len(arms)<T-A
    for a in arms.values():
        assert len(a)<=3
        if len(a)==3:counts['triple']+=1
        if len(a)==2:counts['opposite' if sum(a)==0 else 'adjacent']+=1

seeds = [x+y+(1+x-y)*1j for x,y in product(range(-2,2),repeat=2)]
for mask in range(1,1<<len(seeds)):
    test({v for i,v in enumerate(seeds) if mask>>i&1})
# Two arms with a long detour above the witness; then close the third arm.
arch = {a+b*1j for a,b in product([-2,2],[-1,1,3])} | {-1+4j,1+4j}
test(arch)
test(arch | {1+2j})
print(sorted(counts.items()))
assert all(counts[s] for s in ['hole','adjacent','opposite','triple','A necessary','B necessary'])
print('PASS')
