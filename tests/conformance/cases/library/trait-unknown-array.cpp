/* cf-test
purpose = "Unknown first dimensions contribute to rank and decay preserves the remaining array type"
clauses = ["meta.unary.prop", "meta.unary.cat", "meta.unary.prop.query", "meta.trans.arr", "meta.trans.other"]
mode = "constexpr"
*/
#include <type_traits>
using Grid = const int[][3][4];
using Row = const int[3][4];
static_assert(std::is_array_v<Grid> && !std::is_array_v<Grid &>);
static_assert(std::is_unbounded_array_v<Grid> && !std::is_bounded_array_v<Grid>);
static_assert(!std::is_unbounded_array_v<Row> && std::is_bounded_array_v<Row>);
static_assert(std::rank<Grid>::value == 3 && std::rank_v<Grid *> == 0);
static_assert(std::extent<Grid>::value == 0 && std::extent_v<Grid, 1> == 3);
static_assert(std::extent_v<Grid, 2> == 4 && std::extent_v<Grid, 3> == 0);
static_assert(std::extent_v<Grid, 999> == 0 && std::extent_v<Row &> == 0);
static_assert(std::is_same_v<std::remove_extent_t<Grid>, Row>);
static_assert(std::is_same_v<std::remove_all_extents_t<Grid>, const int>);
static_assert(std::is_same_v<std::remove_all_extents_t<Grid &>, Grid &>);
static_assert(std::is_same_v<std::decay_t<Grid &>, Row *>);
static_assert(std::is_same_v<std::add_pointer_t<Grid &>, Grid *>);
