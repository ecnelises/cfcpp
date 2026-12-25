#include <stdexcept>
#include <string>
import cfcpp.backend;

namespace {
void expect(bool ok, const char *message) {
  if (!ok)
    throw std::runtime_error(message);
}

cf::ir::Module make_module(cf::Target target) {
  cf::ir::Module module;
  module.target = target;
  cf::ir::Function fn;
  fn.name = "main";
  fn.result = cf::ir::Type::I32;

  cf::ir::Inst label;
  label.op = cf::ir::Op::Label;
  label.imm = 1;
  fn.code.push_back(label);

  cf::ir::Inst constant;
  constant.op = cf::ir::Op::Const;
  constant.type = cf::ir::Type::I32;
  constant.dst = 1;
  constant.imm = 42;
  fn.code.push_back(constant);

  cf::ir::Inst ret;
  ret.op = cf::ir::Op::Ret;
  ret.type = cf::ir::Type::Void;
  ret.args = {1};
  fn.code.push_back(ret);

  module.functions.push_back(fn);
  return module;
}
} // namespace

int main() {
  using namespace cf;

  auto macho_module = make_module({Target::ARM64, Target::Darwin});
  auto macho_image = backend::generate(macho_module);
  std::string macho_obj = backend::macho(macho_image);
  expect(macho_obj.size() >= 4 && macho_obj.substr(0, 4) == "\xcf\xfa\xed\xfe",
         "expected Mach-O 64-bit magic header");
  expect(!macho_image.assembly().empty(),
         "expected non-empty ARM64 Darwin assembly");

  auto elf_module = make_module({Target::X64, Target::Linux});
  auto elf_image = backend::generate(elf_module);
  std::string elf_obj = backend::elf(elf_image);
  expect(elf_obj.size() >= 4 && elf_obj.substr(0, 4) == "\x7f"
                                                        "ELF",
         "expected ELF magic header");
  expect(!elf_image.assembly().empty(),
         "expected non-empty x86-64 Linux assembly");
  return 0;
}
