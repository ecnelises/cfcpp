/* cf-test
purpose = "Check special enumerator spellings and the two excluded registrations."
clauses = ["text.encoding.members", "text.encoding.general", "text.encoding.id"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <text_encoding>
#include <type_traits>
using E = std::text_encoding;
static_assert(
    std::is_same_v<std::underlying_type_t<E::id>, std::int_least32_t>);
static_assert(E::max_name_length == 63);
static_assert(E("csUnicode").mib() == E::UCS2);
static_assert(E("csIBBM904").mib() == E::IBM904);
static_assert(E("HZ-GB-2312") == E::HZGB2312);
static_assert(E("NATS-DANO") == E::other);
static_assert(E("NATS-DANO-ADD") == E::other);
static_assert(E("UTF-80") == E::other);
int main() { return 42; }
