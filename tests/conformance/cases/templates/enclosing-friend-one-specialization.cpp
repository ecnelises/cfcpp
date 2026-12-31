/* cf-test
purpose = "Grant access only to the nominated specialization of the sibling template."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct Outer {
  template<class T> class It;
  template<class T> class Handle {
    int x = 42;
    friend class It<int>;
  };
  template<class T> class It {
    Handle<int> h;

  public:
    int run() { return h.x; }
  };
};
int main() {
  Outer::It<int> i;
  return i.run();
}
