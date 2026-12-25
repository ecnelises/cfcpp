/* cf-test
purpose = "Two patterns each specialized in a different component remain unordered."
clauses = ["over.over", "temp.deduct.partial", "temp.func.order"]
mode = "accept"
*/
template<class T> int *get(T);
template<class T> T get(int*);
template<class U> concept CanSelect = requires {
  static_cast<U (*)(U)>(&get);
};
static_assert(!CanSelect<int*>);
