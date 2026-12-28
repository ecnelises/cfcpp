/* cf-test
purpose = "Supply a provider or consumer concept to an imported class template and check failure during substitution."
clauses = ["module.interface", "temp.arg.template", "temp.alias", "temp.constr.concept", "expr.prim.req"]
mode = "run"
years = [26]
result = 42
units = ["units/semantic_concept_application.cppm"]
*/
import semantic_concept_application;

template<class T> concept Small = sizeof(T) == 1;
template<class T> concept Accepted = requires { typename Large<T>; };
template<class T> concept Tiny = requires { typename Satisfying<T, Small>; };
static_assert(Accepted<int> && !Accepted<char>);
static_assert(!Tiny<int> && Tiny<char>);
int main() {
  Large<int> a{40};
  Satisfying<char, Small> b{2};
  return a.item + b.item;
}
