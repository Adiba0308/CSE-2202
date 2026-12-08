#include<bits/stdc++.h>
using namespace std;

double f(double x)
{
    return x*x-4*x-10;
}

int main()
{
    cout<<fixed<<setprecision(6);
    double x1,x2,f1,f2,x0,f0;
    cin>>x1>>x2;

    f1=f(x1);
    f2=f(x2);

    if(f1*f2>0) return 0;

    cout<< "it     x0          x1          x2          f0          f1           f2"<<endl;
    cout<<"---------------------------------------------------------------------------"<<endl<<endl;
  
    int i=0,prev;
    while(1)
    {
        x0=(x1+x2)/2;
        f0=f(x0);
        cout<<i<<"  "<<x0<<"    "<<x1<<"    "<<x2<<"    "<<f0<<"    "<<f1<<"    "<<f2<<endl;
        i++;
        if(f0==0 ) break;
        if(i>30) break;
        if(abs(f0-prev)<0.00001) break;

        if(f1*f0<0) {
            x2=x0;
            f2=f0;
        }
        else
        {
            x1=x0;
            f1=f0;
        }
        prev=f0;  
    }

    cout<<endl<<"----------------------------------------------------------------------"<<endl;
    cout<<"root: "<<(x1+x2)/2<<endl;

    return 0;
}
