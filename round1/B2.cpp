#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; 
    if (!(cin >> T)) return 0;

    const int MAXB = 29;
    while (T--) {
        int l, r; cin >> l >> r;
        int n = r - l + 1;
        vector<int> a(n);
        iota(a.begin(), a.end(), l);

        for (int k = MAXB; k >= 0; --k) {
            int half = 1 << k;
            int i = 0;
            while (i < n) {
                int pref = (l + i) >> (k + 1);
                int j = i;
                while (j < n && ((l + j) >> (k + 1)) == pref) ++j;
                int len0;
                if (((l + i) >> k) & 1) {
                    len0 = 0;
                } else {
                    int offset = (l + i) & (half - 1);
                    len0 = min(j - i, half - offset);
                }
                vector<int> ones; ones.reserve(j - i);
                vector<int> zeros; zeros.reserve(j - i);
                for (int t = i; t < j; ++t) {
                    (((a[t] >> k) & 1) ? ones : zeros).push_back(a[t]);
                }

                int take = min((int)ones.size(), len0);
                vector<int> seg; seg.reserve(j - i);
                for (int u = 0; u < take; ++u) seg.push_back(ones[u]);
                for (int u = 0; u < len0 - take; ++u) seg.push_back(zeros[u]);
                for (int u = take; u < (int)ones.size(); ++u) seg.push_back(ones[u]);
                for (int u = len0 - take; u < (int)zeros.size(); ++u) seg.push_back(zeros[u]);
                for (int t = i, p = 0; t < j; ++t, ++p) a[t] = seg[p];

                i = j;
            }
        }

        ll ans = 0;
        for (int i = 0; i < n; ++i) ans += (ll)((l + i) | a[i]);

        cout << ans << nl;
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << a[i];
        }
        cout << nl;
    }
    return 0;
}
