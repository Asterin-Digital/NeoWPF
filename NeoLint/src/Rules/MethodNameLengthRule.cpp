#include <NeoLint/Rules/MethodNameLengthRule.h>
#include <NeoLint/Core/ASTUtils.h>
#include <NeoLint/Core/RuleContext.h>
#include <NeoLint/Core/RuleRegistry.h>

#include <clang/AST/DeclCXX.h>
#include <clang/ASTMatchers/ASTMatchers.h>
#include <llvm/Support/Casting.h>

#include <cstddef>

namespace neolint
{
namespace
{
constexpr std::size_t kMaxMethodNameLength = 34;
}

using namespace clang::ast_matchers;

std::string_view MethodNameLengthRule::Id() const noexcept
{
    return "neowpf-method-name-length";
}

std::string_view MethodNameLengthRule::Description() const noexcept
{
    return "Require method names to be 34 characters or fewer.";
}

RuleSeverity MethodNameLengthRule::DefaultSeverity() const noexcept
{
    return RuleSeverity::Error;
}

void MethodNameLengthRule::RegisterMatchers(
    MatchFinder& finder, MatchFinder::MatchCallback& callback)
{
    finder.addMatcher(
        cxxMethodDecl(unless(isImplicit())).bind("method-name-length"),
        &callback);
}

void MethodNameLengthRule::OnMatch(
    const MatchFinder::MatchResult& result, RuleContext& context)
{
    const auto* method = result.Nodes.getNodeAs<clang::CXXMethodDecl>(
        "method-name-length");
    if (!method || method->getCanonicalDecl() != method ||
        llvm::isa<clang::CXXConstructorDecl>(method) ||
        llvm::isa<clang::CXXDestructorDecl>(method) ||
        IsDependencyPropertyAccessor(*method)) {
        return;
    }

    if (method->getNameAsString().size() <= kMaxMethodNameLength) {
        return;
    }

    context.Report(Id(), method->getLocation(), context.SettingsFor(Id()).severity,
        "Method name is too long");
}

namespace
{
const RuleRegistrar<MethodNameLengthRule> registrar;
}
}
