#include <algorithm>
#include <cstdint>
#include <cstdio>
using namespace std;
uint64_t cell[2001][2001];

int main(){
    int n,r,c; scanf("%d%d%d",&n,&r,&c);

    uint64_t tot=0;
    for (int i=0; i<r; i++)
        for (int j=0; j<c; j++)
            scanf("%llx",&cell[i][j]),
            tot+=cell[i][j];

    tot/=0xFFFF;
    printf("%d\n",(int) tot);
}
