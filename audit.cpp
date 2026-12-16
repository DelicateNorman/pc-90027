// Cross-check the whole finite language using packed strings, direct
// suffix lookup, and the displacement obtained from signed turn counts.
#define main certificate_main
#include "check.cpp"
#undef main
#include <unordered_map>
#include <unordered_set>
int main() {
    insert_word("III"); insert_word("OOO");
    insert_word("OO",2); insert_word("OOIOO",-2); insert_word("IIOOII",-1);
    grow(0,0,1,0);

    unordered_map<U,int> id;
    unordered_set<U> blocked;
    vector<U> key(g.size());
    key[0]=1; // leading marker; I=0, O=1
    id.reserve(g.size());
    for (size_t i=0;i<g.size();i++) {
        U b=key[i];
        require(b && id.emplace(b,i).second,"duplicate");
        for (int t:{0,1}) {
            int j=g[i].next[t];
            if (j) key[j]=b*2+t;
        }
        if (!g[i].bad) continue;
        blocked.insert(b);
        if (b==8 || b==15) continue;
        int n=63-__builtin_clzll(b);
        require(n>=2 && n<=39,"length");
        // Count O,O and I,I directly on each prefix. For each step,
        // the preceding turns give its heading mod 4.
        int move[4]={1,1000,-1,-1000};
        int sum=0;
        for(int k=1;k<=n;k++) {
            U prefix=b>>(n-k);
            U mask=(U(1)<<(k-1))-1;
            int left=__builtin_popcountll(prefix & (prefix>>1) & mask);
            int right=__builtin_popcountll(~(prefix | (prefix>>1)) & mask);
            sum+=move[(40+left-right)%4];
        }
        require(abs(sum)==1 || abs(sum)==1000,"spurious exclusion");
    }
    auto drop=[](U b) {
        U marker=U(1)<<(62-__builtin_clzll(b));
        return marker | (b & (marker-1));
    };
    complete();
    for (size_t i=0;i<g.size();++i) {
        U b=key[i];
        for (int t:{0,1}) {
            U z=2*b+t;
            while (!id.count(z)) z=drop(z);
            require(id.at(z)==g[i].next[t],"wrong target");
        }
        bool bad=false;
        for(U z=b;z>1;z=drop(z)) if(blocked.count(z)) {bad=true;break;}
        require(g[i].bad==bad,"wrong rejection");
        int fee=2*(b>=4 && (b&3)==3)
               -2*(b>=32 && (b&31)==0b11011)
                 -(b>=64 && (b&63)==0b001100);
        require(fee==g[i].beta,"wrong charge");
    }
    cout << blocked.size() << " exclusions, " << 2*g.size()
         << " transitions and " << g.size() << " suffix labels: PASS\n";
}
