#include <iostream>
using namespace std;
int main(){
 int width=32, height=17;
 for(int i=0;i<height;i++){
  for(int j=0;j<width;j++){
   if(i==0 || i==height-1|| j==0 || j==width-1){
    cout<<"#";
   }else{
    cout<<" ";//INT MAIN FUNCTION
   }
  }
  cout<<endl;
 }
}