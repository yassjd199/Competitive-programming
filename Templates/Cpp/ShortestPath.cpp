vector < vll > Edges;
vll DIS, PAR;
int n, m;
vii negative_path;
int CYCLE;

void Bellman_Ford() {
	DIS.clear();
	PAR.clear();
	DIS.resize(n + 1, (ll) 1e18);
	PAR.resize(n + 1, -1);
	CYCLE = 0;
	DIS[1] = 0;
	// n-1 are engouh for shortest distance finding
	for (int i = 0; i < n; i++) { // n relaxations for negative cycle finding
		CYCLE = 0;
		for (auto ed : Edges) {
			int a, b;
			ll w;
			a = ed[0], b = ed[1], w = ed[2];
			//if (dis[a] == 1e18) continue ; // dont use this condition for cycle finding (some cycles of sz <=3 wont be detected)

			if (DIS[a] + w < DIS[b]) {
				DIS[b] = max(-(ll) 1e18, DIS[a] + w); // for preventing overflow
				CYCLE = b;
				PAR[b] = a;
			}
		}
	}

	if (CYCLE) {
		int x = CYCLE;
		for (int i = 0; i < n; i++) {
			x = PAR[x];
		}
		for (int cur = x;; cur = PAR[cur]) {
			negative_path.emplace_back(cur);
			if (cur == x && negative_path.size() > 1)
				break;
		}
		reverse(all(negative_path));

	}

}
