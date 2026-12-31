/* cf-test
purpose = "An in-class partial specialization can befriend a sibling declared after its primary."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "run"
result = 42
*/
struct Host {
  template<class T> class Grant {};
  template<class> class Access;
  template<class T> class Grant<T *> {
    int x = 42;
    template<class> friend class Access;
  };
  template<class T> class Access {
  public:
    int get() { return Grant<T *>{}.x; }
  };
};
int main() { return Host::Access<int>{}.get(); }
