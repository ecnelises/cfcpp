/* cf-test
purpose = "An explicit constructor does not prevent assignment from a type matched by a dedicated assignment operator."
clauses = ["meta.rel","over.ass"]
mode = "constexpr"
[cxx26]
clauses = ["meta.rel","over.assign"]
*/
#include <type_traits>
struct Channel {
    explicit Channel(int);
    Channel& operator=(int) & noexcept;
    Channel& operator=(long) &;
    Channel& operator=(void*) = delete;
};
static_assert(!std::is_convertible_v<int,Channel>);
static_assert(std::is_assignable_v<Channel&,int>);
static_assert(std::is_nothrow_assignable_v<Channel&,int>);
static_assert(!std::is_assignable_v<Channel,int>);
static_assert(!std::is_nothrow_assignable_v<Channel&,long>);
static_assert(!std::is_assignable_v<Channel&,void*>);
static_assert(!std::is_trivially_assignable_v<Channel&,int>);
