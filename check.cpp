// PC-90027. Standalone certificate generator and verifier. No floating point.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;
using U = uint64_t;
using Wide = unsigned __int128;
constexpr U D = 10000000, CAP = 50000000000;
constexpr int L = 39;
void require(bool ok, const char *msg) {
    if (!ok) { cerr << "FAIL: " << msg << '\n'; exit(1); }
}
Wide fourth(Wide a) { return a*a*a*a; }
// q^4 = (4/23) (19/23)^(2 beta). Check the proposed ceiling of D q.
U upper(U a, U num, U den) {
    require(a > 0 && a <= D && num <= 10000000 && den <= 10000000,
            "fourth power input out of range");
    require(fourth(a-1)*den < fourth(D)*num &&
            fourth(D)*num <= fourth(a)*den, "wrong edge ceiling");
    return a;
}
struct State {
    int next[2] = {}, fail = 0, beta = 0;
    bool bad = false;
};
vector<State> g(1);
void insert_word(const string& w, int beta=0) {
    int i = 0;
    for (char c : w) {
        int t = c == 'O';
        if (!g[i].next[t]) {
            require(g.size() < 10000000, "state cap");
            g[i].next[t] = int(g.size());
            g.emplace_back();
        }
        i = g[i].next[t];
    }
    g[i].bad = (beta == 0);
    g[i].beta = beta;
}
array<int,L+1> hits{};
string w;
bool seen[2*L+1][2*L+1];
// Only a SUBSET of the prohibited factors is needed. Start east.
// Stop at the first nontrivial neighbor of the start; do not add returns.
void grow(int x, int y, int dx, int dy) {
    int n = int(w.size()), r = abs(x)+abs(y);
    if (n+r > L+1) return; // even a shortest route needs r-1 steps
    if (n > 1 && r == 1) {
        insert_word(w);
        ++hits[n];
        return;
    }
    if (n == L || seen[L+x][L+y]) return;
    seen[L+x][L+y] = true;
    for (char c : {'I','O'}) {
        int a=dx, b=dy;
        if (n && c == w.back()) {
            if (n >= 2 && w[n-2] == c) continue;
            if (c == 'O') { a=-dy; b=dx; }
            else          { a=dy; b=-dx; }
        }
        w.push_back(c);
        grow(x+a,y+b,a,b);
        w.pop_back();
    }
    seen[L+x][L+y] = false;
}
void complete() {
    queue<int> q;
    q.push(0);
    while (!q.empty()) {
        int i=q.front(); q.pop();
        State& u=g[i];
        const State& f=g[u.fail];
        if (i) {
            u.beta += f.beta;
            u.bad |= f.bad;
        }
        for (int t : {0,1}) {
            int j=u.next[t];
            if (j) {
                g[j].fail = i ? f.next[t] : 0;
                q.push(j);
            } else if (i) u.next[t] = f.next[t];
        }
    }
}
int main(int argc, char **argv) {
    bool corrupt = argc==2 && string(argv[1])=="--damage";
    require(argc==1 || corrupt, "usage: check [--damage]");
    const U minus=upper(7105100,4*23,19*19);
    const U zero=upper(6457777,4,23);
    const U plus=upper(5334686,4*19*19*19*19,23*23*23*23*23);
    cout << "ceilings " << minus << ' ' << zero << ' ' << plus << '\n';
    g.reserve(5500000);
    insert_word("III"); insert_word("OOO");
    insert_word("OO",2); insert_word("OOIOO",-2); insert_word("IIOOII",-1);
    grow(0,0,1,0);
    for (int k=1;k<=L;k++) if (hits[k]) cout << k << ':' << hits[k] << ' ';
    cout << "\nstates " << g.size() << endl;
    complete();
    vector<U> a(g.size()), x(g.size(),1000000000), y(g.size());
    for (size_t i=0;i<g.size();++i) if (!g[i].bad) {
        switch (g[i].beta) {
            case -1: a[i]=minus; break;
            case 0: a[i]=zero; break;
            case 2: a[i]=plus; break;
            default: require(false,"unrecognized suffix charge");
        }
    }
    // Each product <= CAP*D and even the sum fits in uint64_t.
    for (int t=1;t<=300;t++) {
        bool smaller=true;
        for (size_t i=0;i<g.size();++i) {
            int j=g[i].next[0], k=g[i].next[1];
            U s=a[j]*x[j]+a[k]*x[k];
            y[i]=1+s/D;
            require(y[i]<=CAP,"iteration cap");
            smaller &= y[i]<=x[i];
        }
        if (smaller) {
            cout << "iteration " << t << ", x[root] " << x[0] << '\n';
            if (corrupt) x[0]=1;
            U margin=CAP*D;
            for (U v:x) require(v>0 && v<=CAP,"range");
            for (size_t i=0;i<g.size();++i) {
                Wide z=0;
                for (int j:g[i].next) z+=Wide(a[j])*x[j];
                require(z<Wide(D)*x[i],"no strict contraction");
                margin=min(margin,U(D*x[i]-z));
            }
            cout << "minimum integer slack " << margin << "\nPASS\n";
            return 0;
        }
        x.swap(y);
    }
    require(false,"no certificate");
    return 1;
}
