#include<iostream>
#include<omp.h>
#include<cstdlib>
#include<algorithm>
#include<vector>

using namespace std;

void merge(vector<int> &v,int left,int mid,int right){
    vector<int> leftV(v.begin()+left,v.begin()+mid+1);
    vector<int> rightV(v.begin()+mid+1,v.begin()+right+1);
    int k=left,i=0,j=0;
    while(i<leftV.size() && j<rightV.size()){
        if(leftV[i]<rightV[j]) v[k++]=leftV[i++];
        else v[k++]=rightV[j++];
    }
    while(i<leftV.size()) v[k++]=leftV[i++];
    while(j<rightV.size()) v[k++]=rightV[j++];
}

void SeqMergeSOrt(vector<int> &v,int left,int right){
    if(left<right){
        int mid=(left+right)/2;
        SeqMergeSOrt(v,left,mid);
        SeqMergeSOrt(v,mid+1,right);
        merge(v,left,mid,right);
    }
}
void ParallelMergeSort(vector<int> &v,int left,int right){
    if(left<right){
        int mid=(left+right)/2;
        #pragma omp parallel sections
        {
            #pragma omp section
            ParallelMergeSort(v,left,mid);
            #pragma omp section
            ParallelMergeSort(v, mid+1,right);
        }
        merge(v,left,mid,right);
    }
}
int main(){
    int n;
    cin>>n;
    vector<int> original(n);
    generate(original.begin(),original.end(),rand);
    vector<int> v1(n);
    vector<int> v2(n);
    copy(original.begin(),original.end(),v1.begin());
    copy(original.begin(),original.end(),v2.begin());

    double s1=omp_get_wtime();
    SeqMergeSOrt(v1,0,n-1);
    double e1=omp_get_wtime();
    cout<<e1-s1<<"\n";

    double s2=omp_get_wtime();
    ParallelMergeSort(v2,0,n-1);
    double e2=omp_get_wtime();
    cout<<e2-s2<<"\n";

    return 0;
}
