#include<iostream>
using namespace std;

int main(){
	string password;
	int attempts=0;
	
	while(attempts<3){
		cout<<"Enter your password: ";
		cin>>password;
		
		if(password == "admin123"){
			cout<<"Access Granted"<<endl;
			return 0;
		}
		attempts++;
		cout<<"Wrong password.Attempts left:"<<3 - attempts<<endl;
	}
	cout<<"Maximum attempts reached. Access denied!"<<endl;
	cout<<"Contact costome care for assistance."<<endl;
	return 0;
	
	//basically bthats how safaricom lines operate when you are enetring the unlock pin for the line
}
