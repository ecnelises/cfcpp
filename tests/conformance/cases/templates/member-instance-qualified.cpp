/* cf-test
purpose = "An explicit instantiation can name a member template in an enclosed namespace."
clauses = ["temp.explicit", "temp.deduct.decl"]
mode = "run"
result = 42
*/
namespace numbers {
struct Box {
  template<class T> int get(T value) { return value; }
};
}
template int numbers::Box::get<int>(int);
int main() { return numbers::Box{}.get(42); }
