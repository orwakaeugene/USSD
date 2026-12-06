#include<iostream>
using namespace std;

int main(){
	
	string Password="1950";
	string enteredPassword;
	int attempts=0;
	
	while(attempts<3){
		cout<<"Enter your password: ";
		cin>>enteredPassword;
		
		if(enteredPassword == Password){
			cout<<"Access Granted\n";
			cout<<"Welcome to USSD Service *_*!\n";
			break;
		}
		
		attempts++;
		cout<<"Wrong password.Attempts left:"<<3 - attempts<<endl;
	}
	if(attempts==3){
	cout<<"Maximum attempts reached. Access denied!"<<endl;
	cout<<"Contact costome care for assistance."<<endl;
	return 0;
    }
	
	int choice;
	int amount;
	int balance=1000;
	string phoneNumber;
	int transactions=0;
	string oldPassword;
	string newPassword;
	
	
	while(true){
		cout<<"\n====USSD MENU====\n";
		cout<<"1. Buy Airtime\n";
		cout<<"2. Check Balance\n";
		cout<<"3. Send Money\n";
		cout<<"4. Exit.\n";
		cout<<"5. Change Password\n";
		cout<<"6. Deposit Money\n";
		cout<<"7. Number of Transactions\n";
		cout<<"Enter your choice: ";
		cin>>choice;
		
		if(choice==1){
			cout<<"Enter the amount of airtime you want to buy:";
			cin>>amount;
			
			if(amount<=0){
			cout<<"Invalid amount!\n";
			}
			else if(amount <= balance){
				balance=balance-amount;
			
			cout<<"Airtime of KSH " <<amount<<" purchased successfully\n";
			
			cout<<"Remaining Balance: KSH"<<balance<<endl;
		    }
		    else{
		    	cout<<"Insufficient funds in your account.\n";
			}
		}		
		else if(choice==2){
			cout<<"Your balance is KSH "<<balance<<endl;
		}
		else if(choice==3){
			cout<<"Enter phone number: ";
			cin>>phoneNumber;
			
			cout<<"Enter amount to send: KSH ";
			cin>>amount;
			
			if(amount<=0){
				cout<<"Invalid amount!\n";
			}
			else if(amount<=balance){
				balance=balance-amount;
				
				cout<<"Amount KSH "<<amount<< " sent to "<<phoneNumber<<" successfully\n";
				
				cout<<"Remaining balance: KSH "<<balance<<endl;
				
			}
			else{
				cout<<"Insufficient funds in your account.\n";
			}
		}
		else if(choice==4){
			cout<<"Goodbye *_*,,,,see you another time.";
			break;
		}	
		else if(choice==5){
			cout<<"Enter your current password: ";
			cin>>oldPassword;
			
			if(oldPassword==Password){
				cout<<"Enter new password: ";
				cin>>newPassword;
				Password=newPassword;
				cout << "New Password is: " << Password << endl;
				cout<<"Password changed successfully!\n";
			}   
			else{
				cout<<"Wroong password!\n";
			}
		}
		else if(choice==6){
			 cout<<"Enter amount to deposit: ";
             cin>>amount;

             if(amount > 0){
                balance += amount;
                transactions++;

                cout<<"Deposit successful.\n";
                cout<<"New balance: KSH "<<balance<<endl;
            }
             else{
                 cout<<"Invalid amount!\n";
            }
		}
		else if(choice==7){
			cout << "Total transactions: " << transactions << endl;
		}
		else{
			cout<<"Invalid choice! Please try agin.\n";
		}
		
	}
	return 0;
}
