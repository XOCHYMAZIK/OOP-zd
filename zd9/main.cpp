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
class Group;
class StudentCard {
 unsigned number=0; std::string faculty;
public:
 StudentCard()=default;
 StudentCard(unsigned id,std::string f):number(id),faculty(std::move(f)){}
 unsigned get_id() const {return number;}
 std::string get_faculty() const {return faculty;}
};
class Groupmate {
 inline static unsigned count=0, nextId=1;
 const unsigned id=nextId++;
 std::string firstName="Ivan", lastName="Ivanov";
 int age=18, marksCount=0;
 std::unique_ptr<int[]> marks;
 StudentCard card; Group* group=nullptr;
 friend class Group;
 friend void set_group(Groupmate&,Group*);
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
 Groupmate(const Groupmate& other):Groupmate(other.firstName,other.lastName,other.age,other.marks.get(),other.marksCount) { card=other.card; group=other.group; }
 Groupmate& operator=(const Groupmate& other) {
  if(this!=&other) {
   auto data=copyMarks(other.marks.get(),other.marksCount);
   firstName=other.firstName; lastName=other.lastName; age=other.age;
   marksCount=other.marksCount; marks=std::move(data);
   card=other.card; group=other.group;
  }
  return *this;
 }
 Groupmate(Groupmate&& other) noexcept :firstName(std::move(other.firstName)),lastName(std::move(other.lastName)),age(other.age),marksCount(std::exchange(other.marksCount,0)),marks(std::move(other.marks)),card(std::move(other.card)),group(std::exchange(other.group,nullptr)) { ++count; }
 Groupmate& operator=(Groupmate&& other) noexcept {
  if(this!=&other){ firstName=std::move(other.firstName); lastName=std::move(other.lastName); age=other.age; marksCount=std::exchange(other.marksCount,0); marks=std::move(other.marks); card=std::move(other.card); group=std::exchange(other.group,nullptr); }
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
  temp.card=student.card; temp.group=student.group;
  student=temp; return in;
 }
 void setCard(const StudentCard& value){card=value;}
 const StudentCard& getCard() const{return card;}
 Group* getGroup() const{return group;}
 friend std::ostream& operator<<(std::ostream&,const Groupmate&);
};
class Group {
 std::string name;
public:
 explicit Group(std::string n):name(std::move(n)){}
 std::string getName() const{return name;}
 void changeAge(Groupmate& s,int a){s.age=Groupmate::validAge(a);}
 void changeGroup(Groupmate& s,Group* g){s.group=g;}
};
void set_group(Groupmate& s,Group* g){s.group=g;}
std::ostream& operator<<(std::ostream& out,const Groupmate& s){
 out<<s.firstName<<' '<<s.lastName<<", age: "<<s.age<<", card: "<<s.card.get_id()<<", group: "<<(s.group?s.group->getName():"none")<<", marks:";
 for(int i=0;i<s.marksCount;++i) out<<' '<<s.marks[i];
 return out;
}
int main(){
 int grades[]={5,4,5};
 Groupmate a("alex","smirnov",20,grades,3);
 Groupmate b(a), c;
 c=b;
 Groupmate d(std::move(b)); c=std::move(d);
 Group team("FIT-101"); set_group(a,&team); a.setCard(StudentCard(101,"FIT")); team.changeAge(c,22); team.changeGroup(c,&team);
 std::cout<<a<<'\n'<<c<<'\n';
}
