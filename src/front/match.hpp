#pragma once
#include "front/parser.hpp"

namespace cf::front {
// Match type and value parameters structurally. A call leaves conversions
// of non-dependent parameters to overload resolution; partial class patterns
// require an exact match instead.
struct TemplateMatch {
    Parser& parser;
    const Template& def;
    size_t explicitCount = 0;
    int order = 0;
    Map<Ty> types;
    Map<Expr> values;
    Types packTypes;
    Args packValues;

    const TemplateParam* parameter(const Token& token) const;
    bool any(const Tokens& form) const;
    bool argument(Tokens form, TemplateArgument arg, bool call = false, bool lvalue = false);
    bool list(const vector<Tokens>& forms, const vector<TemplateArgument>& args);
    bool capture(const TemplateParam& param, TemplateArgument arg);
    bool bindPartial(Scope& binding, const Loc& loc) const;
    bool fixed(Tokens form, TemplateArgument arg);
};
TemplateInstance templateInstance(const Template& def, const Scope& binding);
} // namespace cf::front
