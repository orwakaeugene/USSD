#include<iostream>
using namespace std;

int main()
{
	int matrix[3][3];
	
	cout<<"Enter 9 numbers:"<<endl;
	for(int i=0;i<3;i++){
		for(int j=0;j<3;j++){
			cin>>matrix[i][j];
		}
	}
	
	cout<<"\nThe matrix is:"<<endl;
		for(int i=0;i<3;i++){
			for(int j=0;j<3;j++){
				cout<<"\t"<<matrix[i][j];//<<" ";
			}
			cout<<endl;
		}
	return 0;
}
