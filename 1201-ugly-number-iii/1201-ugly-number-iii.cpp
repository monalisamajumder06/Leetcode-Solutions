
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        using ll = long long;
        using i128 = __int128;

        auto lcm = [](ll x, ll y) -> i128 {
            return (i128)x / gcd(x, y) * y;
        };

        i128 ab = lcm(a, b);
        i128 ac = lcm(a, c);
        i128 bc = lcm(b, c);
        i128 abc = ab / gcd((ll)ab, (ll)c) * c;

        ll low = 1;
        ll high = 1LL * n * min({a, b, c});

        while (low < high) {
            ll mid = low + (high - low) / 2;

            i128 count = (i128)mid / a
                       + (i128)mid / b
                       + (i128)mid / c
                       - (i128)mid / ab
                       - (i128)mid / ac
                       - (i128)mid / bc
                       + (i128)mid / abc;

            if (count >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return (int)low;
    }
};
