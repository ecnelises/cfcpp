/* cf-test
purpose = "Constrain dimensions, execution policies and writable output views."
clauses = ["linalg.helpers.concepts", "linalg.algs.reqs"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <linalg>
namespace la = std::linalg;
template <class X, class Y>
concept Copy = requires(X x, Y y) { la::copy(x, y); };
template <class X, class Y>
concept Dot = requires(X x, Y y) { la::dot(x, y); };
template <class P, class X>
concept Scale = requires(P p, X x) { la::scale(p, 2, x); };
using V = std::mdspan<int, std::dims<1>>;
using C = std::mdspan<const int, std::dims<1>>;
using M = std::mdspan<int, std::dims<2>>;
using P =
    std::mdspan<int, std::dims<2>,
                la::layout_blas_packed<la::upper_triangle_t, la::row_major_t>>;
static_assert(Copy<C, V> && !Copy<V, C> && !Copy<M, V> && Copy<P, M> &&
              !Copy<M, P>);
static_assert(Dot<C, V> && !Dot<M, V>);
static_assert(Scale<std::execution::parallel_policy, V> && !Scale<int, V> &&
              !Scale<std::execution::sequenced_policy, C>);
int main() { return 42; }
