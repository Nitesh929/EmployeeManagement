#include<iostream>
#include<fstream>
using namespace std;
struct Employee
{
    int id;
    string name;
    string department;
    float sallery;
};
Employee emp[100];
int Count=0;
const string Filename="employees.txt";
void loadData()
{
    ifstream fin("Filename");
    Count=0;
    while(fin>>emp[Count].id>>emp[Count].name>>emp[Count].department>>emp[Count].sallery)
    {
        Count++;
    }
    fin.close();
}
void saveData()
{
    ofstream fout(Filename);
    for(int i=0;i<Count;++i)
    {
        fout<<emp[i].id<<" "<<emp[i].name<<" "<<emp[i].department<<emp[i].sallery<<endl;
    }
    fout.close();
}
bool Login()
{
    string user,pass;
    int attempt=3;
    while(attempt--)
    {
        cout<<"Enter Username: ";
        cin>>user;
        cout<<"Enter Password: ";
        cin>>pass;
        if(user=="admin" && pass=="admin123")
        {
            cout<<"Login Successfully...";
            return true;
        }
        else
        {
            cout<<"Wrong Credentials! Attempt left "<<attempt<<endl;
        }
    }
    return false;
}
void addEmp()
{
    Employee e;
    cout<<"Enter Employee I'd: ";
    cin>>e.id;
    for(int i=0;i<Count;++i)
    {
        if(emp[i].id==e.id)
        {
            cout<<"Employee ID already exists..!!";
            return ;
        }
    }
    cin.ignore();
    cout<<"Enter Name: ";
    getline(cin,e.name);
    cout<<"Enter Deprtment: ";
    getline(cin,e.department);
    cout<<"Enter Sallery per Annum: ";
    cin>>e.sallery;
    if(e.sallery<=0)
    {
        cout<<"Sallery must be positive!\n";
        return;
    }
    emp[Count++]=e;
    saveData();
    cout<<"\nEmployee Added Successfully\n\n";
}
void viewEmp()
{
    if(Count==0)
    {
        cout<<"No records founds...!!\n";
        return;
    }
    cout<<"---Employee list---"<<endl;
    for(int i=0;i<Count;++i)
    {
        cout<<"   ID:   "<<emp[i].id<<"   |   Name:   "<<emp[i].name<<"   |Department:   "<<emp[i].department<<"   |Sallery:   "<<emp[i].sallery<<endl;
    }
}
void searchEmp()
{
    int id;
    cout<<"Enter employee i'd: ";
    cin>>id;
    for(int i=0;i<Count;++i)
    {
        if(emp[i].id==id)
        {
            cout<<"Employee found Successfully..!!"<<endl;
            cout<<"Name of Employee : "<<emp[i].name<<endl;
            cout<<"Department : "<<emp[i].department<<endl;
            cout<<"Sallery : "<<emp[i].sallery<<endl;
            return;
        }
    }
    cout<<"Employee Not Found...!!";
}
void UpdateEmp()
{
    int id;
    cout<<"Enter employee ID to update: ";
    cin>>id;
    for(int i=0;i<Count;++i)
    {
        if(emp[i].id==id)
        {
            cout<<"Enter New Name: ";
            cin>>emp[i].name;
            cout<<"Enter New Department: ";
            cin>>emp[i].department;
            cout<<"Enter New Sallery: ";
            cin>>emp[i].sallery;
            if(emp[i].sallery<=0)
            {
                cout<<"Sallery must be positive...!!"<<endl;
                return ;
            }
            saveData();
            cout<<"Employee Updated Successfully..!!";
            return;
        }
    }
    cout<<"Employee not found...!!";
}
void DeleteEmp()
{
    int id;
    cout<<"Enter Employee i'd: ";
    cin>>id;
    for(int i=0;i<Count;++i)
    {
        if(emp[i].id==id)
        {
            for(int j=i;j<Count-1;++j)
            {
                emp[j]=emp[j+1];
            }
            Count--;
            saveData();
            cout<<"Employee Delete Successfully..!!";
            return ;
        }
    }
    cout<<"Employee not found...!!\n";
}
void SortSallery()
{
    for(int i=0;i<Count-1;++i)
    {
        for(int j=i+1;j<Count;++j)
        {
            if(emp[i].sallery<emp[j].sallery)
            {
                Employee temp=emp[i];
                emp[i]=emp[j];
                emp[j]=temp;
            }
        }
    }
    cout<<"Employee Sorted by Sallery (High to Low)...!";
}
int main()
{
    loadData();
    if(!Login())
    {
        cout<<"Exiting Program...\n";
        return 0;
    }
    int choice;
    do
    {
       cout<<"\n---Employee Management System---\n";
       cout<<"1.Add Employee\n2.View Employees\n3.Search Employees\n4.Update Employees\n5.Delete Employees\n6.Sort by Sallery\n7.Exit\n";
       cout<<"\nEnter Choice: ";
       cin>>choice;

       switch(choice) 
       {
        case 1: addEmp();
            break;
        case 2: viewEmp();
            break;
        case 3: searchEmp();
            break;
        case 4: UpdateEmp();
            break;
        case 5: DeleteEmp();
            break;
        case 6: SortSallery();
            break;
        case 7:cout<<"Exiting\n";
            break;
        default: cout<<"Invalid Choice...!!";
            break;                   
       }
    } while (choice!=7);
    return 0;
}