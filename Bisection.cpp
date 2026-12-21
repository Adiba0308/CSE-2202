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


/*
//sin(x)=-exp(-x)+x/5

#include<bits/stdc++.h>
using namespace std;

double f(double x){
    return sin(x)+exp(-x)-x/5;
}

int main()
{
    cout<<fixed<<setprecision(7);
    double a,b,xo,fa,fb,fo,e=0.000001;
    cin>>a>>b;
    fa=f(a); fb=f(b);

    if(fa*fb>0){
        cout<<"No Root Available!"<<endl;
        return 0;
    }

    cout<<"_____________________________________________________________________________________________________________"<<endl;
    cout<<"-------------------------------------------------------------------------------------------------------------"<<endl;
    cout<<"No|         a|         b|      f(a)|       f(b)|        x0|      f(x0)| Sign|  Rel Error|  Interval|  Update"<<endl;
    cout<<"_____________________________________________________________________________________________________________"<<endl;
    cout<<"-------------------------------------------------------------------------------------------------------------"<<endl;

    int i=1; double pre=a,in,error;
    string up,sign,sp,s=" ";

    while(1){
        xo=(a+b)/2;
        fo=f(xo);

        in=b-a;
        error=abs((xo-pre)/xo);

        sign=(fo>0)? "+":"-";
        sp=(fo>0)? " ":"";
        up=(fa*fo<0)? "upper":"lower";
        if(i>9) s="";

        cout<<s<<i<<"| "<<a<<"| "<<b<<"| "<<fa<<"| "<<fb<<"| "<<xo<<"| "<<sp<<fo<<"|    "<<sign<<"|  "<<error<<"| "<<in<<"|  "<<up<<endl;
        if(fo==0) break;
        if(error<=e) break;

        if(up=="upper"){
            b=xo; fb=fo;
        }
        else{
            a=xo; fa=fo;
        }
        pre=xo;
        i++;
    }
    cout<<"Final Root (approx): "<<xo<<endl;
    cout<<"Total Iterations: "<<i<<endl;

    return 0;
}

*/
