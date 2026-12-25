/* cf-test
purpose = "Grant template friendship through global qualification and an inline namespace"
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace n { inline namespace v { namespace detail {
template<class T> class Reader {
public:
  int get(T &obj) { return obj.value; }
};
}
template<class T> class Box {
  int value = 42;
  template<class U> friend class ::n::detail::Reader;
};
}}
int main() {
  n::Box<int> box;
  return n::detail::Reader<n::Box<int>>{}.get(box);
}
