#include <bits/stdc++.h>
using namespace std;
int main() 
{
  vector<string> accounts;
  vector<int> passwords;
  vector<int> balances;
  int choose;
  string name;
  int password;
  float balance;
  string again;
  while (true)
  {

    cout << " Hello welcome to our Bank 🤗\n";
    cout << " choose what you want to do :\n";
    cout << " 1 : new account \n 2 : deposit \n 3 : withdraw \n 4 : search \n";
    cin >> choose;
    if (choose == 1)
    {
      while (true)
      {
        int i;
        cout << " Enter the name : ";
        cin >> name;
        if ( name == "exit")
        {
          break;
        }
        cout << " Create new password : ";
        cin >> password;
        for ( i = 0; i < accounts.size(); i++)
        {
          if ( accounts[i] == name && passwords[i] == password )
          {
            cout << "Sorry! These name and passwoed are already exist Enter another name and password 😊\n";
            break;
          }
          else if( accounts[i] == name )
          {
            cout << "Sorry! This name is already exist Enter another name 😊\n";
            break;
          }
          else if ( passwords[i] == password )
          {
            cout << "Sorry! This passwoed is already exist Enter another password 😊\n";
            break;
          }
        }
        if (i == accounts.size())
        {
          break;
        }
      }
       if ( name == "exit")
        {
          cout << "Thanks for choosing our bank 🥰\n";
          break;
        }
        cout << " Enter the balance that you want to put : ";
        cin >> balance;
        accounts.push_back(name);
        passwords.push_back(password);
        balances.push_back(balance);
        cout << " The account created successfully 🤩 \n";
      }
    else if (choose == 2)
      {
        while (true)
        {
          float amount;
          cout << " Enter the name : ";
          cin >> name;
          if (name == "exit")
          {
            break;
          }
          cout << " Enter the password : ";
          cin >> password;
          int i;
        for (i = 0; i < accounts.size();i++)
        {
          if (accounts[i] == name && passwords[i] == password)
          {
            cout << "Enter the amount that you want to deposit : ";
            cin >> amount;
            balances[i] = balances[i] + amount;
            cout << " The Operation is successful 🤩 \n";
            break;
          }
          
        }
        if( i == accounts.size())
        {
          cout << " Wrong name or password! 🙄 \n";
          cout << " Try again \n";
        }
        if(i < accounts.size())
        {
          break;
        }
        }
      }
    else if (choose == 3)
    {
      
      while(true){
        float amount;
        cout << " Enter the name : ";
        cin >> name;
        cout << " Enter the password : ";
        cin >> password;
        int i;
        for ( i = 0; i < accounts.size();i++)
        {
          if (accounts[i] == name && passwords[i] == password)
          {
            while (true)
            {
              cout << " Enter the amount that you want to withdraw : ";
              cin >> amount;
              if ( amount > balances[i])
              {
                cout << " For sorry! Your balance is not enough write another amount 😔 \n";
              }
              else if (amount <= balances[i])
              {
                cout << " The Operation is successful 🤩 \n";
                balances[i] = balances[i] - amount;
                cout << " Your balance now is " << balances[i] << "\n";
                break;
              } 
              
            } 
            break;
          }
        }
         if (i == accounts.size())
        {
          cout << " Wrong name or password! 🙄 \n";
          cout << " Try again \n";
        }
      if (i < accounts.size())
      {
        break;
      }
      if (name == "exit")
      {
        break;
      }
     }
    }
    else if(choose == 4 )
    {
      cout << "Enter the password : ";
      cin >> password;
      
      int i;
      for ( i = 0; i < accounts.size();i++)
      {

        if( passwords[i] == password)
        {
          cout << "The account name is : " << accounts[i] << "\n";
          cout << "The balance is : " << balances[i] << "\n";
          break;
        }
        
      }
      if (i == accounts.size())
     {
       cout << "There isn't any account by this password!\n";
       cout << "If you want to create new account just tell us 😊 \n";
     }
    }
      
    while (true)
    {
      cout << "Do you want to do any another operation ? Y/N \n";
      
      cin >> again;
      
      if ( again == "Y" || again == "y")
      {
        break;
      }
      else if ( again == "N" || again == "n")
      {
        cout << "Thanks for choosing our bank 🥰\n";
        break;
      }
      else {
        cout << "Chosse Y or N !\n";
      }
    }
    if (again == "N")
    {
      break;
    }
  }  
}
  