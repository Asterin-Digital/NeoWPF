#include <NeoLint/Core/DiagnosticsSink.h>
#include <NeoLint/Core/RuleContext.h>
#include <NeoLint/Rules/MethodNameLengthRule.h>

#include <clang/AST/ASTConsumer.h>
#include <clang/ASTMatchers/ASTMatchFinder.h>
#include <clang/Frontend/CompilerInstance.h>
#include <clang/Frontend/FrontendActions.h>
#include <clang/Tooling/Tooling.h>

#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <string_view>

namespace
{
class RuleAdapter final : public clang::ast_matchers::MatchFinder::MatchCallback
{
public:
    RuleAdapter(neolint::MethodNameLengthRule& rule, neolint::RuleContext& context)
        : rule_(rule), context_(context) {}

    void run(const clang::ast_matchers::MatchFinder::MatchResult& result) override
    {
        rule_.OnMatch(result, context_);
    }

private:
    neolint::MethodNameLengthRule& rule_;
    neolint::RuleContext& context_;
};

class RuleConsumer final : public clang::ASTConsumer
{
public:
    RuleConsumer(clang::ASTContext& ast, neolint::DiagnosticsSink& diagnostics)
        : context_(ast, config_, diagnostics), adapter_(rule_, context_)
    {
        rule_.RegisterMatchers(finder_, adapter_);
    }

    void HandleTranslationUnit(clang::ASTContext& ast) override
    {
        finder_.matchAST(ast);
    }

private:
    neolint::RuleConfig config_;
    neolint::RuleContext context_;
    neolint::MethodNameLengthRule rule_;
    RuleAdapter adapter_;
    clang::ast_matchers::MatchFinder finder_;
};

class RuleAction final : public clang::ASTFrontendAction
{
public:
    explicit RuleAction(neolint::DiagnosticsSink& diagnostics)
        : diagnostics_(diagnostics) {}

    std::unique_ptr<clang::ASTConsumer> CreateASTConsumer(
        clang::CompilerInstance& compiler, llvm::StringRef) override
    {
        return std::make_unique<RuleConsumer>(compiler.getASTContext(), diagnostics_);
    }

private:
    neolint::DiagnosticsSink& diagnostics_;
};

neolint::DiagnosticList Analyze(std::string_view code)
{
    neolint::DiagnosticsSink diagnostics;
    EXPECT_TRUE(clang::tooling::runToolOnCodeWithArgs(
        std::make_unique<RuleAction>(diagnostics), std::string(code),
        {"-std=c++20"}));
    return diagnostics.Diagnostics();
}
}

TEST(MethodNameLengthRuleTests, Allows34CharMethodName)
{
    const auto diagnostics = Analyze(R"(
struct Sample
{
    void abcdefghijklmnopqrstuvwxyzabcdefgh();
};
)");

    EXPECT_TRUE(diagnostics.empty());
}

TEST(MethodNameLengthRuleTests, Reports35CharMethodNameAsError)
{
    const auto diagnostics = Analyze(R"(
struct Sample
{
    void abcdefghijklmnopqrstuvwxyzabcdefghi();
};
void Sample::abcdefghijklmnopqrstuvwxyzabcdefghi() {}
)");

    ASSERT_EQ(diagnostics.size(), 1u);
    EXPECT_EQ(diagnostics[0].ruleId, "neowpf-method-name-length");
    EXPECT_EQ(diagnostics[0].severity, neolint::RuleSeverity::Error);
    EXPECT_EQ(diagnostics[0].message, "Method name is too long");
}

TEST(MethodNameLengthRuleTests, IgnoresLongFreeFunctionNames)
{
    const auto diagnostics = Analyze(R"(
void abcdefghijklmnopqrstuvwxyzabcdefghi();
)");

    EXPECT_TRUE(diagnostics.empty());
}

TEST(MethodNameLengthRuleTests, IgnoresDependencyPropertyAccessors)
{
    const auto diagnostics = Analyze(R"(
struct DependencyProperty {};
struct Sample
{
    static const DependencyProperty& ExtraordinarilyLongDependencyPropertyProperty();
};
)");

    EXPECT_TRUE(diagnostics.empty());
}
