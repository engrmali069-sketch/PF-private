#include<iostream>
using namespace std;
int main() {
  int sum=0;
    int j;
    for(int i=1;i<=500;i++){
      sum=0; 
	   for (int j=1;j<=500;j++){
           if(j<i){
		   
		   if(i%j==0){
               sum=sum+j;    
           }
       }
        
       }
       if (sum==i){
               cout<<i<<" ";
           }
        cout<<endl;
   }
    
    return 0;
}