/* cf-test
purpose = "Instantiating a class skips constrained-out members and member templates"
clauses = ["temp.explicit", "temp.constr.decl"]
mode = "run"
result = 42
*/
template<class T> struct Record {
  int size() const {return 42;}
  int disabled() requires (sizeof(T) == 0) {return T::invalid;}
  template<class U> int later() {return U::invalid;}
};
extern template struct Record<int>;
template struct Record<int>;
int main() {return Record<int>{}.size();}
