/* cf-test
purpose = "A reference wrapper is trivially copyable and converts to a reference. Only unwrap_ref_decay removes cv and reference before unwrapping."
clauses = ["refwrap.const","refwrap.access","meta.trans.other"]
mode = "constexpr"
*/
#include <functional>
using W = std::reference_wrapper<int>;
static_assert(std::is_trivially_copyable_v<W>);
static_assert(std::is_convertible_v<W, int&>);
static_assert(std::is_constructible_v<W, int&>);
static_assert(!std::is_constructible_v<W, int>);
static_assert(std::is_same_v<std::unwrap_reference_t<W>,int&>);
static_assert(std::is_same_v<std::unwrap_reference_t<const W&>,const W&>);
static_assert(std::is_same_v<std::unwrap_ref_decay_t<const W&>,int&>);
