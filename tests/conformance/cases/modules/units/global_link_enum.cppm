export module global_link_enum;
extern "C++" {
namespace wire {
enum class Flag { A = 42 };
int get(Flag f) { return int(f); }
} // namespace wire
}
