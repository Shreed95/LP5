#include<iostream>
#include<vector>
#include<omp.h>
#include<cstdlib>

using namespace std;

int main(){
    int n=15000;
    vector<int> v(n);
    for(int i=0;i<n;i++) v[i]= rand()%1000;
    long long sum_par=0;
    int min_par=v[0],max_par=v[0];
    double start=omp_get_wtime();
    #pragma omp parallel for reduction(max:max_par) reduction(min:min_par) reduction(+:sum_par)
    for(int i=0;i<n;i++){
        sum_par+=v[i];
        if(max_par<v[i]) max_par=v[i];
        if(min_par<v[i]) min_par=v[i];
    }
    double end=omp_get_wtime();
    cout << "Minimum : " << min_par << endl;
    cout << "Maximum : " << max_par << endl;
    cout << "Sum     : " << sum_par << endl;
    cout<<end-start<<"\n";
    return 0;
}