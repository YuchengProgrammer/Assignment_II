#include <iostream>
using namespace std;
int main() {
	int n, b, h, w, p, a;
	while(cin >> n >> b >> h >> w) {
		int best = b + 1; // cheapest cost found so far (b + 1 means "none within budget")
		while(h--) {
			cin >> p; // price for one person
			bool enough = false;
			// fix: use a separate counter, because `while(w--)` used up w for the first hotel
			for (int i = 0; i < w; i++) {
				cin >> a; // beds for each weekend
				if (a >= n) enough = true;
			}
			// the whole group fits in one weekend, and the total price is within budget
			if (enough && n * p < best) best = n * p;
		}
		if (best <= b) cout << best << '\n';
		else cout << "stay home" << '\n';
	}
	return 0;
}
