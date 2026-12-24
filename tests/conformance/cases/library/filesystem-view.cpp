/* cf-test
purpose = "Use a selected allocator when producing native and generic character strings."
clauses = ["fs.path.native.obs", "fs.path.generic.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <memory_resource>
int main() {
  std::byte buffer[4096];
  std::pmr::monotonic_buffer_resource pool(buffer, sizeof(buffer),
                                           std::pmr::null_memory_resource());
  std::pmr::polymorphic_allocator<char16_t> a(&pool);
  std::filesystem::path p(u8"long//path//whose//names//require//storage/🧭");
  auto native = p.string<char16_t>(a);
  auto generic = p.generic_string<char16_t>(a);
  if (native.get_allocator().resource() != &pool ||
      generic.get_allocator().resource() != &pool)
    return 1;
  return generic == u"long/path/whose/names/require/storage/🧭" &&
                 native.size() == generic.size() + 5
             ? 42
             : 2;
}
