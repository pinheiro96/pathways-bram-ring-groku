/* OpenSSL SLH-DSA-SHA2-128s signing/verification time on this box (thread CPU time), median of N. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/evp.h>
#include <openssl/opensslv.h>
static double cpu(void){ struct timespec t; clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t); return t.tv_sec + t.tv_nsec*1e-9; }
static int cmpd(const void*a,const void*b){ double x=*(const double*)a,y=*(const double*)b; return (x>y)-(x<y); }
int main(int argc,char**argv){
    int N = argc>1?atoi(argv[1]):10;
    EVP_PKEY *k = EVP_PKEY_Q_keygen(NULL,NULL,"SLH-DSA-SHA2-128s");
    if(!k){fprintf(stderr,"keygen failed\n");return 1;}
    unsigned char msg[32]; memset(msg,7,32);
    unsigned char *sig=NULL; size_t siglen=0;
    EVP_MD_CTX *s = EVP_MD_CTX_new(), *v = EVP_MD_CTX_new();
    EVP_DigestSignInit_ex(s,NULL,NULL,NULL,NULL,k,NULL);
    EVP_DigestSign(s,NULL,&siglen,msg,32); sig=malloc(siglen);
    EVP_DigestSign(s,sig,&siglen,msg,32);
    double *ts=calloc(N,sizeof(double)), *tv=calloc(N,sizeof(double));
    for(int i=0;i<N;i++){
        size_t l=siglen; double t0=cpu();
        EVP_DigestSignInit_ex(s,NULL,NULL,NULL,NULL,k,NULL);
        EVP_DigestSign(s,sig,&l,msg,32);
        ts[i]=cpu()-t0;
        t0=cpu();
        EVP_DigestVerifyInit_ex(v,NULL,NULL,NULL,NULL,k,NULL);
        int ok=EVP_DigestVerify(v,sig,l,msg,32);
        tv[i]=cpu()-t0;
        if(ok!=1){fprintf(stderr,"verify failed\n");return 1;}
    }
    qsort(ts,N,sizeof(double),cmpd); qsort(tv,N,sizeof(double),cmpd);
    printf("{\"openssl\":\"%s\",\"alg\":\"SLH-DSA-SHA2-128s\",\"runs\":%d,\"sig_len\":%zu,\"sign_s_median\":%.3f,\"sign_s_min\":%.3f,\"sign_s_max\":%.3f,\"verify_ms_median\":%.3f}\n",
        OPENSSL_VERSION_TEXT,N,siglen,ts[N/2],ts[0],ts[N-1],tv[N/2]*1e3);
    return 0;
}
