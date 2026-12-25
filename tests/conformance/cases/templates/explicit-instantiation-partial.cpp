/* cf-test
purpose = "An explicit class instantiation selects the matching partial specialization"
clauses = ["temp.explicit", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Ptr { int get() {return T::missing;} };
template<class T> struct Ptr<T*> { int get() {return 42;} };
template struct Ptr<int*>;
int main(){return Ptr<int*>{}.get();}
