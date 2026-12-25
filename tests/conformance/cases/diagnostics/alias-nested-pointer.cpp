/* cf-test
purpose = "A nested alias cannot create a pointer to the reference returned by another alias."
clauses = ["temp.alias", "dcl.ptr"]
mode = "diagnose"
code = "E.type.reference"
*/
template<class T> using Ref = T &;
template<class T> using Ptr = T *; // cf-fail
template<class T> using Bad = Ptr<Ref<T>>;
Bad<int> p;
int main() { return 42; }
