#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

struct DSU {
    int n; vector<int> p;
    DSU(int n=0): n(n), p(n+1) { iota(p.begin(), p.end(), 0); }
    int find(int x){ return p[x]==x ? x : p[x]=find(p[x]); }
    void erase_pos(int x){ p[x] = (x>0 ? find(x-1) : 0); } // bỏ ô x
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; 
    if(!(cin>>T)) return 0;
    while(T--){
        int n,m; cin>>n>>m;

        unordered_map<int, pair<int,int>> mp; // k -> (Lk, Rk)
        mp.reserve(m*2);
        for(int i=0;i<m;i++){
            int k,l,r; cin>>k>>l>>r;
            auto &pr = mp[k];
            if(pr.second==0 && pr.first==0 && !mp.count(k)) pr = {l,r};
            else{
                pr.first  = max(pr.first , l);
                pr.second = (pr.second==0 && pr.first!=l ? min(r, pr.second) : min(pr.second, r));
            }
        }
        bool ok = true;
        for(auto &kv: mp) if(kv.second.first > kv.second.second) ok=false;
        if(!ok){ cout<<0<<"\n"; continue; }

        // Tập (l_k, k) để tạo trần U[i]
        vector<pair<int,int>> Llist;
        Llist.reserve(mp.size());
        for(auto &kv: mp){
            int k = kv.first, Lk = kv.second.first;
            if(Lk>0) Llist.push_back({Lk, k});
        }
        sort(Llist.begin(), Llist.end());

        vector<int> U(n+1);
        priority_queue<int, vector<int>, greater<int>> minh;
        int ptr = (int)Llist.size()-1;
        for(int i=n;i>=1;i--){
            while(ptr>=0 && Llist[ptr].first >= i){
                minh.push(Llist[ptr].second);
                --ptr;
            }
            int cap = i-1;
            if(!minh.empty()) cap = min(cap, minh.top());
            U[i] = cap;
        }

        struct Job{int D, val;};
        vector<Job> jobs; jobs.reserve(mp.size());
        for(auto &kv: mp){
            int k = kv.first;
            int Rk = kv.second.second;
            if(Rk < n) jobs.push_back({Rk+1, k+1}); // chỉ khi f(k) ≤ Rk < n mới cần mốc
        }
        sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b){
            if(a.D!=b.D) return a.D<b.D;
            return a.val<b.val;
        });

        vector<int> L(n+1, 0);
        DSU dsu(n);
        int need = 0;    // max(k+1) đã thấy tới deadline hiện tại
        int hostPos = 0; // vị trí đang “gánh” need (có thể nâng cấp tại chỗ)

        for(auto &jb: jobs){
            if(jb.val <= need) continue; // đã được mốc hiện tại gánh
            need = jb.val;

            int limit = min(jb.D, n);
            int pos = dsu.find(limit);
            while(pos>0 && U[pos] < need){ // ô yếu không gánh nổi — bỏ hẳn
                dsu.erase_pos(pos);
                pos = dsu.find(pos);
            }
            if(pos==0){ ok=false; break; }
            hostPos = pos;                 // gán/âng cấp mốc tại pos
            L[hostPos] = max(L[hostPos], need);
            // LƯU Ý: KHÔNG erase pos — để lần sau có thể nâng cấp tại cùng vị trí
        }
        if(!ok){ cout<<0<<"\n"; continue; }

        long long ans = 1;
        for(int i=1;i<=n;i++){
            int hi = min(U[i], i-1);
            int lo = L[i];
            int ways = hi - lo + 1;
            if(ways <= 0){ ans = 0; break; }
            ans = (ans * ways) % MOD;
        }
        cout << (ans % MOD) << "\n";
    }
    return 0;
}
