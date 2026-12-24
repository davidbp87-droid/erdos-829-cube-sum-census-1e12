// Exact census of representations n = a^3 + b^3, 1 <= a <= b, n <= 10^12.
// Method 1: process sum-range chunks of width 10^10; radix-sort encoded keys
// key = n*10001 + a inside each chunk; count multiplicities of n.
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t cubes[10001];
static uint64_t thresholds[] = {1000000ULL,10000000ULL,100000000ULL,1000000000ULL,
                                10000000000ULL,100000000000ULL,1000000000000ULL};
#define NTHR 7
// cumulative counters: pairs, distinct, exactly1, exactly2, exactly3, at_least4, max_reps
static uint64_t cur[7], snap[NTHR][7];
static int thr_ptr = 0;
static FILE *ge2;

static uint64_t icbrt_floor(uint64_t x){ // x <= 10^12
  uint64_t lo=0, hi=10001;
  while(lo+1<hi){uint64_t mid=(lo+hi)/2; if(cubes[mid]<=x) lo=mid; else hi=mid;}
  return lo;
}
static uint64_t icbrt_ceil(uint64_t x){
  uint64_t r=icbrt_floor(x); return cubes[r]==x?r:r+1;
}
static void snapshot_until(uint64_t s){ // snapshot thresholds < s
  while(thr_ptr<NTHR && thresholds[thr_ptr]<s){
    memcpy(snap[thr_ptr],cur,sizeof cur); thr_ptr++;
  }
}
static void radix_sort(uint64_t *a, uint64_t *b, size_t n){
  static size_t cnt[65536];
  for(int pass=0;pass<4;pass++){
    memset(cnt,0,sizeof cnt);
    for(size_t i=0;i<n;i++) cnt[(a[i]>>(16*pass))&0xffff]++;
    size_t sum=0;
    for(int i=0;i<65536;i++){size_t c=cnt[i]; cnt[i]=sum; sum+=c;}
    for(size_t i=0;i<n;i++){uint64_t v=a[i]; b[cnt[(v>>(16*pass))&0xffff]++]=v;}
    uint64_t *t=a; a=b; b=t;
  }
  // 4 passes: data back in original a
}
int main(void){
  for(uint64_t i=0;i<=10000;i++) cubes[i]=i*i*i;
  ge2=fopen("data/list_ge2.txt","w");
  if(!ge2){perror("list_ge2");return 1;}
  const uint64_t N=1000000000000ULL, CH=10000000000ULL;
  size_t cap=2000000;
  uint64_t *keys=malloc(cap*8), *tmp=malloc(cap*8);
  if(!keys||!tmp){fprintf(stderr,"alloc fail\n");return 1;}
  for(uint64_t L=0; L<N; L+=CH){
    uint64_t R=L+CH; if(R>N+1) R=N+1; // sums in [L,R), R exclusive; last chunk includes N
    size_t n=0;
    for(uint64_t b=1;b<=10000;b++){
      uint64_t cb=cubes[b];
      if(cb>=R) break; // a>=1 so sum>cb>=R; larger b only worse
      if(cb+cb<L) continue; // max sum with a<=b is 2cb
      uint64_t alo=1, ahi=b;
      if(L>cb) alo=icbrt_ceil(L-cb);
      if(R-1-cb < cubes[b]){ if(R-1<cb) continue; ahi=icbrt_floor(R-1-cb); }
      if(alo<1) alo=1;
      for(uint64_t a=alo;a<=ahi;a++){
        uint64_t s=cb+cubes[a];
        if(s<L||s>=R) continue;
        if(n>=cap){cap*=2; keys=realloc(keys,cap*8); tmp=realloc(tmp,cap*8); if(!keys||!tmp)return 1;}
        keys[n++]=s*10001ULL+a;
      }
    }
    radix_sort(keys,tmp,n);
    size_t i=0;
    while(i<n){
      uint64_t s=keys[i]/10001ULL;
      size_t j=i;
      while(j<n && keys[j]/10001ULL==s) j++;
      uint64_t reps=j-i;
      snapshot_until(s);
      cur[0]+=reps; cur[1]+=1;
      if(reps==1)cur[2]++; else if(reps==2)cur[3]++; else if(reps==3)cur[4]++; else cur[5]++;
      if(reps>cur[6])cur[6]=reps;
      if(reps>=2){
        fprintf(ge2,"%llu",(unsigned long long)s);
        for(size_t t=i;t<j;t++){
          uint64_t a=keys[t]%10001ULL;
          uint64_t b=icbrt_floor(s-cubes[a]);
          if(cubes[a]+cubes[b]!=s){fprintf(stderr,"bad rep %llu %llu\n",(unsigned long long)s,(unsigned long long)a);return 1;}
          fprintf(ge2," %llu %llu",(unsigned long long)a,(unsigned long long)b);
        }
        fprintf(ge2,"\n");
      }
      i=j;
    }
    fprintf(stderr,"chunk L=%llu pairs=%zu\n",(unsigned long long)L,n);
  }
  while(thr_ptr<NTHR){memcpy(snap[thr_ptr],cur,sizeof cur); thr_ptr++;}
  fclose(ge2);
  FILE *out=fopen("data/counts.csv","w");
  fprintf(out,"threshold,pairs,distinct,exactly1,exactly2,exactly3,at_least4,max_reps\n");
  for(int i=0;i<NTHR;i++){
    fprintf(out,"%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu\n",
      (unsigned long long)thresholds[i],
      (unsigned long long)snap[i][0],(unsigned long long)snap[i][1],
      (unsigned long long)snap[i][2],(unsigned long long)snap[i][3],
      (unsigned long long)snap[i][4],(unsigned long long)snap[i][5],
      (unsigned long long)snap[i][6]);
    printf("%llu pairs=%llu distinct=%llu e1=%llu e2=%llu e3=%llu ge4=%llu max=%llu\n",
      (unsigned long long)thresholds[i],
      (unsigned long long)snap[i][0],(unsigned long long)snap[i][1],
      (unsigned long long)snap[i][2],(unsigned long long)snap[i][3],
      (unsigned long long)snap[i][4],(unsigned long long)snap[i][5],
      (unsigned long long)snap[i][6]);
  }
  fclose(out);
  return 0;
}
