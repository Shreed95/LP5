#include <iostream>
#include<algorithm>
#include<omp.h>
#include<vector>
#include<cstdlib>
using namespace std;
void SeqBubbleSort(vector<int> &v1){
    int n=v1.size();
    for(int i=0;i<n;i++){
        for(int j=0;j<n-i-1;j++){
            if(v1[j]>v1[j+1]) swap(v1[j],v1[j+1]);
        }
    }
}
void ParallelBubbleSort(vector<int> &v2){
    int n=v2.size();
    for(int i=0;i<n;i++){
        if(i%2==0){
            #pragma omp parallel for
            for(int j=0;j<n-1;j+=2){
                if(v2[j]>v2[j+1]) swap(v2[j],v2[j+1]);
            }
        }
        else{
            #pragma omp parallel for
            for(int j=0;j<n-1;j+=2){
                if(v2[j]>v2[j+1]) swap(v2[j],v2[j+1]);
            }
        }
    }
}
int main(){
    int n;
    cin>>n;
    omp_set_num_threads(4);
    vector<int> original(n);
    generate(original.begin(),original.end(),rand);
    vector<int> v1(n);
    vector<int> v2(n);
    copy(original.begin(),original.end(),v1.begin());
    copy(original.begin(),original.end(),v2.begin());

    double s1=omp_get_wtime();
    SeqBubbleSort(v1);
    double e1=omp_get_wtime();
    cout<<e1-s1<<"\n";

    double s2=omp_get_wtime();
    ParallelBubbleSort(v2);
    double e2=omp_get_wtime();
    cout<<e2-s2<<"\n";

    return 0;
}
