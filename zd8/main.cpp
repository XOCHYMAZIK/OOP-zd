#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <vector>
#include <list>
#include <set>
#include <utility>
#include <memory>
class Groupmate {
 inline static unsigned count=0, nextId=1;
 const unsigned id=nextId++;
 std::string firstName="Ivan", lastName="Ivanov";
 int age=18, marksCount=0;
 std::unique_ptr<int[]> marks;
 static std::string formatName(std::string name) {
  if(name.empty()) throw std::invalid_argument("Empty name");
  for(char& c:name) c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  if(!name.empty()) name.front()=static_cast<char>(std::toupper(static_cast<unsigned char>(name.front())));
  return name;
 }
 static int validAge(int value) {
  if(value<16 || value>100) throw std::out_of_range("Age"); return value;
 }
 static std::unique_ptr<int[]> copyMarks(const int* data,int size) {
  if(size<0 || (size>0 && !data)) throw std::invalid_argument("Marks array");
  if(size==0) return {};
  auto result=std::make_unique<int[]>(size);
  for(int i=0;i<size;++i) {
   if(data[i]<2 || data[i]>5) throw std::out_of_range("Mark"); result[i]=data[i];
  }
  return result;
 }
public:
 Groupmate() { ++count; }
 Groupmate(const std::string& fn,const std::string& ln,int a,const int* m,int size)
 :firstName(formatName(fn)),lastName(formatName(ln)),age(validAge(a)),marksCount(size),marks(copyMarks(m,size)) { ++count; }
 Groupmate(const Groupmate& other):Groupmate(other.firstName,other.lastName,other.age,other.marks.get(),other.marksCount) { }
 Groupmate& operator=(const Groupmate& other) {
  if(this!=&other) {
   auto data=copyMarks(other.marks.get(),other.marksCount);
   firstName=other.firstName; lastName=other.lastName; age=other.age;
   marksCount=other.marksCount; marks=std::move(data);
  }
  return *this;
 }
 Groupmate(Groupmate&& other) noexcept :firstName(std::move(other.firstName)),lastName(std::move(other.lastName)),age(other.age),marksCount(std::exchange(other.marksCount,0)),marks(std::move(other.marks)) { ++count; }
 Groupmate& operator=(Groupmate&& other) noexcept {
  if(this!=&other){ firstName=std::move(other.firstName); lastName=std::move(other.lastName); age=other.age; marksCount=std::exchange(other.marksCount,0); marks=std::move(other.marks); }
  return *this;
 }
 ~Groupmate(){ --count; }
 std::string getFirstName() const{return firstName;}
 std::string getLastName() const{return lastName;}
 int getAge() const{return age;}
 int getMarksCount() const{return marksCount;}
 int getMark(int i) const {if(i<0 || i>=marksCount) throw std::out_of_range("Index"); return marks[i];}
 void setFirstName(const std::string& v){firstName=formatName(v);}
 void setLastName(const std::string& v){lastName=formatName(v);}
 void setAge(int v){age=validAge(v);}
 unsigned getId() const{return id;}
 static unsigned getCount(){return count;}
 static void printCount(){std::cout<<"Total Groupmate: "<<count<<'\n';}
 bool operator<(const Groupmate& other) const{return id<other.id;}
 friend std::istream& operator>>(std::istream& in,Groupmate& student){
  std::string fn,ln; int a,size;
  if(!(in>>fn>>ln>>a>>size)) return in;
  if(size<0){in.setstate(std::ios::failbit);return in;}
  std::vector<int> data(size);
  for(int& mark:data) if(!(in>>mark)) return in;
  Groupmate temp(fn,ln,a,data.data(),size);
  student=temp; return in;
 }
 friend std::ostream& operator<<(std::ostream& out,const Groupmate& s){
  out<<s.firstName<<' '<<s.lastName<<", age: "<<s.age<<", marks:";
  for(int i=0;i<s.marksCount;++i) out<<' '<<s.marks[i];
  return out;
 }
};
int main(){
 int grades[]={5,4,5};
 Groupmate a("alex","smirnov",20,grades,3);
 Groupmate b(a), c;
 c=b;
 Groupmate d(std::move(b)); c=std::move(d);
 std::cout<<a<<'\n'<<c<<'\n';
}
