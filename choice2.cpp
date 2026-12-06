#include<iostream>
using namespace std;

int main(){
	
	int choice;
	
	while(true){
		cout<<"=====FOOD MENU====="<<endl;
	cout<<"0. EXIT"<<endl;
	cout<<"1. PILAU"<<endl;
	cout<<"2. UGALI KALES"<<endl;
	cout<<"3. RICE BEANS"<<endl;
	cout<<"4. RICE POTATOES"<<endl;
	cout<<"5. JUICE"<<endl;
	cout<<"6. CHIPS KUKU"<<endl;
	
	cout<<"Enter your choice: ";
	cin>>choice;
	
	if(choice==1){
		cout<<"Your choice is PILAU.";
	}
	else if(choice==2){
		cout<<"Your choice is UGALI KALES.";
	}
	else if(choice==3){
		cout<<"Your choice is RICE BEANS.";
	}
	else if(choice==4){
		cout<<"Your choice is RICE POTATOES.";
	}
	else if(choice==5){
		cout<<"Your choice is JUICE.";
	}
	else if(choice==6){
		cout<<"Your choice is CHIPS KUKU.";
	}
	else if(choice==0){
		cout<<"GOODBYE *_*!";
		break;
	}
	else{
		cout<<"Sorry our dear customer, you have etered an invalid choice";
	}
	
	}
	
	
	
return 0;
}

