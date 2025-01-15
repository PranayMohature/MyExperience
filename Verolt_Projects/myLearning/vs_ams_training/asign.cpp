#include<bits/stdc++.h>
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;
int main(){
    //basic vector operations
    int n,m,k,s,v;
    cout<<"********VECTORS*********"<<endl;
    vector<int> v1{1,2,3,4,5,6,7,8,9};
    cout<<"Values of vector are: [";
    for(auto i:v1){
        cout<<i<<" ";
    }
    cout<<"]"<<endl;

    v1.push_back(21);
    v1.push_back(17);
    cout<<"\n*******After adding new elements to vector*******"<<endl;
    cout<<"\nupdated vector: [";
    for(auto i:v1){
        cout<<i<<" ";
    }
    cout<<"]"<<endl;
    cout<<"\nelement at index 2: "<<v1.at(2);
    cout<<"\nelement at index 5: "<<v1.at(5)<<endl;
    v1.pop_back();
    cout<<"\nupdated vector after removal: [";
    for(auto i:v1){
        cout<<i<<" ";
    }
    cout<<"]"<<endl;
    cout<<"\nsize:"<<v1.size();
    cout<<"\ncapacity:"<<v1.capacity()<<endl;

    //applying given algorithm all_of ,begin,end;
    bool allEven = std::all_of(v1.begin(), v1.end(),[](int x){return x % 2 == 0;});
    cout << "\nAll elements are even: " <<std::boolalpha<<allEven <<endl;

    //applying given algorithm find,distance;
    cout<<"\nenter number to be find: ";
    cin>>n;
    auto it = std::find(v1.begin(), v1.end(), n);
    if (it != v1.end()) {
        auto dis=std::distance(v1.begin(), it);
        cout << "Found ("<< n <<") at position: " << dis <<endl;
    }

    //applying given algorithm count ,search;
    cout<<"\nenter number to get its count: ";
    cin>>m;
    int cnt = count(v1.begin(),v1.end(),m);
    cout << "Number of("<<m<<")s: " << cnt <<endl;

    //applying given algorithm mismatch
    vector<int> v2 = {1,2,3,4,5,70,80,90,100};
    auto mismatch_obj = mismatch(v1.begin(),v1.end(),v2.begin());
    if (mismatch_obj.first != v1.end()) {
        cout <<"\nMismatch at position in v1 & v2: "<<distance(v1.begin(), mismatch_obj.first) <<endl;
    }

    //applying given algorithm equal;
    bool Equal = equal(v1.begin(), v1.end(), v2.begin());
    cout <<"\nVectors v1 & v2 are equal? : "<<std::boolalpha<<Equal<<endl;

    //applying given algorithm transform;
    vector<int> transformed;
    transform(v1.begin(),v1.end(),back_inserter(transformed),[](int x){ return x * 10; });
    cout << "\nTransformed vector: ";
    for (int num:transformed) {
        cout << num << " ";
    }
    cout<<endl;

    //applying given algorithm copy,move;
    vector<int> v3 = {10,20,30,40,50,60,70,80};
    vector<int> v4 = v3;
    vector<int> v5 = move(v3);
    cout<<"\n+++++++++++++++++++++++++++++++++++++++++";
    cout << "\nCopied vector: ";
    for (auto& num : v4) {
        cout << num << " ";
    }
    cout << "\nMoved vector: ";
    for (auto& num:v5) {
        cout << num << " ";
    }
    cout<<endl;

    //applying given algorithm swap ,replace;
    swap(v1[0],v1[1]);
    cout<<"++++++++++++++++++++++++++++++++++++++++";
    cout << "\nSwapped vector: ";
    for (auto& num:v1) {
        cout << num << " ";
    }
    replace(v1.begin(),v1.end(),6,99);
    cout << "\nReplaced vector: ";
    for (auto& num:v1) {
        cout << num << " ";
    }
    cout<<endl;

    //applying given algorithm reverse ,rotate;
    reverse(v1.begin(),v1.end());
    cout<<"++++++++++++++++++++++++++++++++++++++++";
    cout << "\nReversed vector: ";
    for (auto& num:v1) {
        cout << num << " ";
    }
    rotate(v1.begin(),v1.begin()+2,v1.end());
    cout << "\nRotated vector: ";
    for (auto& num:v1) {
        cout << num << " ";
    }
    cout<<endl;
    //applying given algorithm suffle ,unique;
    shuffle(v1.begin(),v1.end(),default_random_engine(0));
    cout<<"++++++++++++++++++++++++++++++++++++++++";
    cout << "\nShuffled vector: ";
    for (auto& num:v1) {
        cout << num << " ";
    }
    unique(v1.begin(),v1.end());
    cout << "\nUnique elements in vector: ";
    for (auto& num:v1) {
        cout << num << " ";
    }
    cout<<endl;
    
    //applying given algorithm remove ,fill;
    
    cout<<"++++++++++++++++++++++++++++++++++++++++";
    cout<<"\nEnter the number to be removed: ";
    cin>>k;
    remove(v1.begin(),v1.end(),k);
    cout << "\nRemoved ("<<k<<") from vector: ";
    for (auto& num:v1) {
        cout << num << " ";
    }

    cout<<"\nEnter the number to be filled: ";
    cin>>s;
    fill(v1.begin(),v1.end(),s);
    cout << "\nFilled vector with ("<<s<<"): ";
    for (auto& num:v1) {
        cout << num << " ";
    }
    cout<<endl;
    return 0;
}
/*********************************************************************************/

// #include <iostream>
// #include <vector>
// #include <array>
// #include <unordered_map>

// struct Emp {
//     std::string name;
//     int empId;
// };
// int main() {
   
//     std::vector<Emp> em = {{"Pranay", 101},{"Sanket", 102},{"Omkar", 103}};

//     std::array<int, 3> emp_Ids = {101, 102, 103};

    
//     std::unordered_map<int, std::string> emp_Map;
//     for (auto& emp : em) {
//         emp_Map[emp.empId] = emp.name;
//     }

//     std::cout << "Employee Details:\n";
//     for (auto& emp : em) {
//         std::cout << "Name: " << emp.name << ", ID: " << emp.empId <<std::endl;
//     }

//     int srch;
//     again:
//         std::cout << "Enter Employee ID to be  searched: ";
//         std::cin>>srch;

//         if (emp_Map.find(srch) != emp_Map.end()) {
//             std::cout << "EmployeeID-> " << srch << " is: " << emp_Map[srch] <<std::endl;
//         } 
//         else{
//             std::cout << "EmployeeID-> " << srch << " not found."<<std::endl;
//             goto again;
//         }

//     return 0;
// }

/*********************************************************************/
// #include<bits/stdc++.h>
 
// class Vehicle{
//     private:
//         std::string name;
//         std::string model;
//         int yearOfLaunch;
//     protected:
//         int topSpeed;
//     public:
//         std::string getName(){
//             return name;
//         }
//         std::string getModel(){
//             return model;
//         }
//         int getYearOfLaunch(){
//             return yearOfLaunch;
//         }
//         int getTopSpeed(){
//             return topSpeed;
//         }
//         void setName(std::string name){
//             this->name = name;
//         }
//         void setModel(std::string model){
//             this->model = model;
//         }
//         void setYearOfLaunch(int yearOfLaunch){
//             this->yearOfLaunch = yearOfLaunch;
//         }
//        virtual void setTopSpeed(int topSpeed){
//             this->topSpeed = topSpeed;
//         }
// };
 
// class Car : public Vehicle {
//     public:
//         void setTopSpeed(int topSpeed) override{
//             this->topSpeed = topSpeed;
//         }
// };
 
// class Bike : public Vehicle{
//     public:
//         void setTopSpeed(int topSpeed) override{
//             this->topSpeed = topSpeed;
//         }
// };
// int main(){
   
//     Car c;
//     Bike b;
//     c.setName("BMW");
//     c.setModel("X5");
//     c.setYearOfLaunch(2018);
//     c.setTopSpeed(120); 
//     b.setTopSpeed(80);
//     std::cout << b.getTopSpeed() << std::endl;
//     std::cout<<c.getName()<<std::endl;
//     std::cout<<c.getModel()<<std::endl;
//     std::cout<<c.getYearOfLaunch()<<std::endl;
//     std::cout<<c.getTopSpeed();
//     return 0;
// }
