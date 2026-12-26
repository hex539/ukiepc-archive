#include <iostream>
#include <algorithm>
using namespace std;

int n, m, out[100000], left;
pair<int,int> s[100000];
pair<int,pair<int,int> > b[100000];

int main() {
	cin >> n >> m;
	for (int i = 0; i < n; i++) cin >> s[i].first;
	for (int i = 0; i < n; i++) s[i].second = i;
	for (int i = 0; i < m; i++) {
		cin >> b[i].second.first;
		b[i].second.second = i;
	}
	for (int i = 0; i < m; i++) cin >> b[i].first;
	sort(s, s + n);
	sort(b, b + m);
	for (int i = 0; i < m; i++) for (int j = n-1; j >= 0; j--) {
		if (b[i].second.first >= s[j].first && out[s[j].second] == 0) {
			out[s[j].second] = b[i].second.second + 1;
			break;
		}
	}
	bool possible = true;
	for (int i = 0; i < n; i++) if (out[i] == 0) possible = false;
	if (!possible) cout << "impossible" << endl;
	else for (int i = 0; i < n ; i++) cout << out[i] << " ";
}
