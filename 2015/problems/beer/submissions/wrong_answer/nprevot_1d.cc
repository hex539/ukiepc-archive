#include <iostream>
#include <math.h>
#include <string>

using namespace std;

string names[8];
int unitsT6[8];
int costsT100[8];

int minCostT100[1201];
int used[1201];

int getInt(int factor) {
    double d;
    cin >> d;
    return round(factor * d);
}

#define FOR(i, n) for (int i = 0; i < n; i++)

#define PRINT(tab, n) cout << #tab << ": "; FOR(i, n) cout << tab[i] << ", "; cout << endl

int main() {
    int d;
    int mT100 = getInt(100);
    int uT6 = getInt(6);
    cin >> d;

    
    for (int i = 0; i < d; i++) {
        cin >> names[i];
        int strength;
        cin >> strength;
        string size;
        cin >> size;
        if (size.length() <= 2) {
            cout << "size not engough" << endl;
            cout << "size is " << size << endl;
        }
        int n = size[2] - '0';
        unitsT6[i] = (6/n) * strength;
        costsT100[i] = getInt(100);
    }
    minCostT100[0] = 0;
    for (int ucT6 = 1; ucT6 <= uT6; ucT6++) {
        minCostT100[ucT6] = 99999;
    }
    for (int ucT6 = 0; ucT6 <= uT6; ucT6++) {
        for (int i = 0; i < d; i++) {
            int newCost = minCostT100[ucT6] + costsT100[i];
            int newUnit = ucT6 + unitsT6[i]; 
            if (newCost < minCostT100[newUnit]) {
                minCostT100[newUnit] = newCost;
                used[newUnit] = i;
            }
        }
    }
    if (minCostT100[uT6] > mT100) {
        cout << "IMPOSSIBLE" << endl;
    } else {
        int ucT6 = uT6; 
        int count[d];
        for (int i = 0; i < d; i++) {
            count[i] = 0;
        }
        while (ucT6 != 0) {
            count[used[ucT6]]++; 
            ucT6 = ucT6 - unitsT6[used[ucT6]];
        }
        for (int i = 0; i < d; i++) {
            if (count[i] == 0) continue;
            cout << names[i] << " " << count[i] << endl;
        }

    }
}

