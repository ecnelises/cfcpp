/* cf-test
purpose = "Do not equate (N + 1) * 2 in a composed mapping with the directly written N + 1 * 2."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V> concept Positive = (V > 0);
template<int X> concept Double = Positive<X * 2>;
template<int Y> concept Adjusted = Double<Y + 1> && true;
template<int N> requires Positive<N + 1 * 2> int pick();
template<int N> requires Adjusted<N> int pick();
int main() { return pick<1>(); } // cf-fail
