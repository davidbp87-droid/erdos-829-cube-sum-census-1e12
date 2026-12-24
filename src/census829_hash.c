// Independent second method: per-chunk (width 10^9) open-addressing hash table counting
// multiplicities of n=a^3+b^3 (1<=a<=b<=10^4, n<=10^12). Prints the same
// threshold table as census829.c plus an FNV-1a hash over (n,reps) for reps>=2
// in increasing n order within each chunk (chunks processed in order, but
// hash-table iteration order is NOT sorted; so we collect ge2 entries per
// chunk, sort them by n with qsort, then hash).
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
static uint64_t cubes[10001];
static uint64_t thresholds[]={1000000ULL,10000000ULL,100000000ULL,1000000000ULL,
                              10000000000ULL,100000000000ULL,1000000000000ULL};
#define NTHR 7
static uint64_t icbrt_floor(uint64_t x){uint64_t lo=0,hi=10001;while(lo+1<hi){uint64_t m=(lo+hi)/2;if(cubes[m]<=x)lo=m;else hi=m;}return lo;}
static uint64_t icbrt_ceil(uint64_t x){uint64_t r=icbrt_floor(x);return cubes[r]==x?r:r+1;}
#define TSIZE (1<<21)
#define TMASK (TSIZE-1)
static uint64_t tkey[TSIZE]; static uint8_t tcnt[TSIZE];
static int cmp64(const void*a,const void*b){uint64_t x=*(uint64_t*)a,y=*(uint64_t*)b;return x<y?-1:x>y;}
int main(void){
  for(uint64_t i=0;i<=10000;i++)cubes[i]=i*i*i;
  const uint64_t N=1000000000000ULL,CH=1000000000ULL;
  uint64_t snap[NTHR][7]; memset(snap,0,sizeof snap);
  uint64_t fnv=1469598103934665603ULL;
  uint64_t *ge2=malloc(200000*8);
  int *used=malloc(TSIZE*sizeof(int));
  for(int i=0;i<TSIZE;i++){tkey[i]=UINT64_MAX;tcnt[i]=0;}
  for(uint64_t L=0;L<N;L+=CH){
    uint64_t R=L+CH; if(R>N+1)R=N+1;
    size_t distinct=0;
    for(uint64_t b=1;b<=10000;b++){
      uint64_t cb=cubes[b];
      if(cb>=R)break;
      if(cb+cb<L)continue;
      uint64_t alo=1,ahi=b;
      if(L>cb)alo=icbrt_ceil(L-cb);
      if(R-1>=cb && R-1-cb<cubes[b])ahi=icbrt_floor(R-1-cb);
      for(uint64_t a=alo;a<=ahi;a++){
        uint64_t s=cb+cubes[a];
        if(s<L||s>=R)continue;
        uint64_t h=(s*11400714819323198485ULL)>>(64-21);
        while(tkey[h]!=UINT64_MAX && tkey[h]!=s) h=(h+1)&TMASK;
        if(tkey[h]==UINT64_MAX){tkey[h]=s;tcnt[h]=1;used[distinct++]=(int)h;}
        else tcnt[h]++;
      }
    }
    if(distinct>TSIZE/2){fprintf(stderr,"table too full %zu\n",distinct);return 1;}
    size_t ng=0;
    for(size_t ui=0;ui<distinct;ui++){int i=used[ui];
      uint64_t s=tkey[i], reps=tcnt[i];
      for(int t=0;t<NTHR;t++) if(s<=thresholds[t]){
        snap[t][0]+=reps; snap[t][1]++;
        if(reps==1)snap[t][2]++;else if(reps==2)snap[t][3]++;else if(reps==3)snap[t][4]++;else snap[t][5]++;
        if(reps>snap[t][6])snap[t][6]=reps;
      }
      if(reps>=2) ge2[ng++]=s*4+reps;
    }
    for(size_t ui=0;ui<distinct;ui++){tkey[used[ui]]=UINT64_MAX;tcnt[used[ui]]=0;}
    qsort(ge2,ng,8,cmp64);
    for(size_t i=0;i<ng;i++){uint64_t v=ge2[i]; for(int k=0;k<8;k++){fnv^=(v>>(8*k))&0xff; fnv*=1099511628211ULL;}}
    fprintf(stderr,"chunk L=%llu distinct=%zu ge2=%zu\n",(unsigned long long)L,distinct,ng);
  }
  for(int t=0;t<NTHR;t++)
    printf("%llu pairs=%llu distinct=%llu e1=%llu e2=%llu e3=%llu ge4=%llu max=%llu\n",
      (unsigned long long)thresholds[t],(unsigned long long)snap[t][0],(unsigned long long)snap[t][1],
      (unsigned long long)snap[t][2],(unsigned long long)snap[t][3],(unsigned long long)snap[t][4],
      (unsigned long long)snap[t][5],(unsigned long long)snap[t][6]);
  printf("fnv1a_ge2_n_reps=%016llx\n",(unsigned long long)fnv);
  return 0;
}
