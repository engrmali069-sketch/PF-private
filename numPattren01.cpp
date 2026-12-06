#include<iostream>
using namespace std;
int main() {
    int n=10;
    for(int i=1;i<=n;i++){
    	int num=i;
        for(int j=n;j>=i;j--){
    
            cout<<num<<" ";
            num++;
        }
        cout<<endl;
    }
    return 0;
}