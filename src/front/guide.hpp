#pragma once
#include "front/parser.hpp"

namespace cf::front {
struct GuideMember {
  string name;
  Tokens spelling;
  bool constant = false;
};

// A guide retains the lexical context of the class that supplied the
// constructor. For alias and inherited guides, projection is the list
// of arguments of that class in terms of the deduced template.
struct DeductionGuide {
  Template pattern;
  const Template *source;
  Tokens head, injected;
  vector<size_t> parameter_names;
  vector<GuideMember> members;
  vector<Tokens> projection;
  bool inherited = false, aggregate = false, copy = false;
  static vector<DeductionGuide> collect(Parser &use, const Template &target,
                                        const Args &args, bool designated,
                                        const Loc &loc);
  string result(Parser &bound, const Template &target, const Loc &loc) const;

private:
  static void gather(Parser &use, const Template &target, const Template &def,
                     const vector<Tokens> &arguments, const Args &args,
                     bool designated, bool inherited, const Loc &loc,
                     vector<const Template *> &path,
                     vector<DeductionGuide> &out);
  static void substitute(Tokens &tokens, const Map<Tokens> &replacements,
                         vector<size_t> *positions = nullptr);
  void transform(Parser &use, const Template &target, const Loc &loc);
};
} // namespace cf::front
