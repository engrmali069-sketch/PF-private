// This built in function calculates largest of three numbers 


#include <iostream>
using namespace std;
 double largest;
 double findLargest(double a ,double b,double c){
    if (a>=b && a>=c) {
        largest =a;
    }
    else if (b>=a && b>=c)  {
        largest=b;
    }
    else {
        largest = c;
    }
    return largest;
}

int main() {
    double a,b,c;
   cout<<"Enter three numbers a,b and c respectvely :"<<endl;
    cin>>a>>b>>c;
    cout<<"largest of the given numbers is "<<findLargest(a,b,c);
   
    return 0;
}