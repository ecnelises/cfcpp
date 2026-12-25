/* cf-test
purpose = "A trailing function declaration does not instantiate an unavailable class definition"
clauses = ["temp.inst", "dcl.fct"]
mode = "accept"
*/
template<class T> struct Product { using Result = typename T::missing; };
auto make_product() -> Product<int>;
auto signature = &make_product;
