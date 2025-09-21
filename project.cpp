#include <iostream>
#include <fstream>

using namespace std;

struct courses{
  string coursename;
  int credit;
  float grade;
};

struct student{
    string name;
    int id;
    string nationalid;
    int numcourses;
    float gpa;
    courses co[100];
};  

int studentcount=0;
student stu[100];

void add_student()
{
    student s;
    cin.ignore();
    cout << "enter name : ";
    getline(cin,s.name);
    
    for(int i=0 ; i<s.name.length();i++)
    {
        if(!((s.name[i]<='z' && s.name[i]>='a' )||( s.name[i]<='Z' && s.name[i]>='A') || s.name[i]==' '))
        {
            cout << " invalid name \n";
            return;
        }
    }
    cout << "enter id : " ;
    cin >> s.id;
    cin.ignore();
    cout << " enter national id : ";
    getline(cin, s.nationalid);
    if(s.nationalid.length()!=14)
    {
      cout << "invalid national id \n";
      return;
    }
    for(int i=0 ; i<s.nationalid.length();i++)
    {
        if(!(s.nationalid[i] >= '0' && s.nationalid[i] <= '9'))
        {
            cout << " invalid national id \n";
            return;
        }
    }
    stu[studentcount]=s;
    studentcount++;
    cout << "student added\n";
}


int findindex (int in){
  student s;
  for(int i=0 ; i<studentcount; i++)
  {
    if(stu[i].id==in)
    {
      return i;
    }
  }
  return -1;
}

void addcourses(){
  if(studentcount ==0 ){
    cout << " no students to save \n";
    return;
  }
  int idd;
  cout << "enter student id : ";
  cin >> idd;
  int found=findindex(idd);
  if(found==-1)
  {
    cout << "student not found ";
    return;
  }
  int input;
  cout << " enter number of courses : ";
  cin >> input;
  stu[found].numcourses=input;
  
  for(int i=0 ; i<input ; i++)
  {
    cout<<"enter course name : ";
    cin.ignore();
    getline(cin, stu[found].co[i].coursename);
    cout<<"enter course credit : ";
    cin >> stu[found].co[i].credit;
    cout<<"enter course grade : ";
    cin >> stu[found].co[i].grade;
    
  }
  cout << "courses added \n";
}

void calcgpa()
{
  int id;
  cout << " enter id : ";
  cin >> id;
  int found=findindex(id);
  if(found ==-1)
  {
    cout << "student not found \n";
    return;
  }
  int up=0 , down=0 ;
  for(int i=0 ; i<stu[found].numcourses; i++)
  {
    up += stu[found].co[i].credit*stu[found].co[i].grade;
    down += stu[found].co[i].credit;
  }
  if(down == 0)
    {
        cout << "No courses to calculate GPA\n";
        return;
    }
  stu[found].gpa=(float)up/down;
  cout << " gpa calculated \n";
}


void showstudent()
{
  int id;
  cout << " enter id : ";
  cin >> id;
  int found=findindex(id);
  if(found ==-1)
  {
    cout << "student not found \n";
    return;
  }
  cout << "name : " << stu[found].name<<endl;
  cout << "id : " << stu[found].id<<endl;
  cout << "national id : " << stu[found].nationalid<<endl;
  cout << "gpa : " << stu[found].gpa<<endl;
  cout << "courses\n";
  for(int i=0 ; i<stu[found].numcourses;i++)
  {
    cout << "=============\n";
    cout << "course name : " <<stu[found].co[i].coursename <<endl;
    cout << "course grade : " <<stu[found].co[i].grade <<endl;
  }
}

void save()
{
  ofstream in("students.txt");
  in << studentcount << endl;
  if(studentcount ==0 ){
    cout << " no students to save \n";
    in.close();
    return;
  }
  for(int i=0; i<studentcount ; i++)
  {
    in<<stu[i].name<< endl;
    in<<stu[i].id<< endl;
    in<<stu[i].nationalid<< endl;
    in<<stu[i].numcourses<< endl;
    in<<stu[i].gpa<< endl;
    for(int j=0 ; j<stu[i].numcourses ; j++)
    {
      in << stu[i].co[j].coursename<< endl;
      in << stu[i].co[j].credit<< endl;
      in << stu[i].co[j].grade<< endl;
    }
  }
  in.close();
  cout << " data saved\n";
}

void load()
{
  ifstream out("students.txt");
  out >> studentcount;
  out.ignore();
  for(int i=0 ; i<studentcount ; i++)
  {
    getline(out,stu[i].name);
    out >> stu[i].id;
    out >> stu[i].nationalid;
    out >> stu[i].numcourses;
    out >> stu[i].gpa;
    out.ignore();
    for(int j=0 ; j<stu[i].numcourses; j++)
    {
      getline(out, stu[i].co[j].coursename);
      out >> stu[i].co[j].credit;
      out >> stu[i].co[j].grade;
    }
  }
}

void deletestudent()
{
  int id;
  cout << " enter id : ";
  cin >> id;
  int found=findindex(id);
  if(found ==-1)
  {
    cout << "student not found \n";
    return;
  }

  for (int i=found ; i<studentcount-1 ;i++)
  {
    stu[i]=stu[i+1];
  }
  studentcount--;
  cout << " student deleted\n";
}

void ubdate(){
  int idd;
  cout << " enter id : ";
  cin >> idd;
  int found=findindex(idd);
  if(found ==-1)
  {
    cout << "student not found \n";
    return;
  }
  cout << " 1 : ubdate name \n";
  cout << " 2 : ubdate id \n";
  cout << " 3 : ubdate national id \n";
  cout << " 4 : ubdate all";
  int n;
  cin >> n;
  switch(n)
  {
    case 1:
    cout << " enter new name : ";
    cin.ignore();
    getline(cin , stu[found].name);
    ;
    break;
    case 2:
    cout << " enter new id : ";
    cin >> stu[found].id;
    ;
    break;
    case 3:
    cout << " enter new national id : ";
    cin >> stu[found].nationalid;
    ;
    break;
    case 4:
    cout << " enter new name : ";
    cin.ignore();
    getline(cin , stu[found].name);
    cout << " enter new id : ";
    cin >> stu[found].id;
    cout << " enter new national id : ";
    cin >> stu[found].nationalid;
    ;
    break;
  }
  
}

void sort()
{
   if(studentcount ==0 ){
    cout << " no students to save \n";
    return;
  }

  for(int i=0; i<studentcount-1; i++)
   {
        for(int j=0; j<studentcount-i-1; j++) 
        {
            if(stu[j].gpa < stu[j+1].gpa) 
            {
                swap(stu[j], stu[j+1]);
            }
        }
   }
   for (int i=0 ; i<studentcount ; i++)
   {
    cout << i+1 << " => " <<stu[i].name <<" GPA = "<<stu[i].gpa<<endl;
   }

}


int main()
{
    cout << " Student Information System (SIS)"<<endl;
    
        
       while(true){
    int n;
    cout << "================\n";
    cout << "1 : add student\n";
    cout << "2 : add courses\n";
    cout << "3 : calc GPA \n";
    cout<< "4 : show student\n";
    cout << "5 : save the inputed data\n";
    cout << "6 : delete student \n";
    cout << "7 : ubdate student\n";
    cout << "8 : show sorted students\n";
    cout << "9 : exit\n";
    cin >> n;

    switch(n){
        case 1: add_student();
         break;
        case 2: addcourses();
         break;
        case 3 : calcgpa();
        break;
        case 4: showstudent();
        break;
        case 5: save();
        break;
        case 6 : deletestudent();
        break;
        case 7: ubdate();
        break;
        case 8: sort();
        break;
        case 9:cout << "exited";
        return 0;
        default: cout << "Invalid choice\n";
    }
}
    
    
}