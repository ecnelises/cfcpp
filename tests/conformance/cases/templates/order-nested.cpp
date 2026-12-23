/* cf-test
purpose = "Order pointer layers within a class template argument"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "run"
result = 42
*/
template <class T> struct W {};
template <class T> int pick(W<T>) { return 0; }
template <class T> int pick(W<T *>) { return 42; }
int main() { return pick(W<int *>{}); }
