#include <gtest/gtest.h>
#include <any>
#include "../src/Engine.h"
#include "../src/Subject.h"

TEST(WrapperEngineTest, BasicExample) {
    class TestSubject {
    public:
        int f3(int arg1, int arg2) {
            return arg1 + arg2;
        }
    };

    TestSubject subj;
    Wrapper wrapper(&subj, &TestSubject::f3, {{"arg1", 0}, {"arg2", 0}});

    Engine engine;
    engine.register_command(&wrapper, "command1");

    std::any result = engine.execute("command1", {{"arg1", 4}, {"arg2", 5}});
    EXPECT_EQ(std::any_cast<int>(result), 9);
}

TEST(WrapperEngineTest, AllSubjectFunctions) {
    Subject subj;
    Engine engine;

    //регистрация функций
    engine.register_command(new Wrapper(&subj, &Subject::sum, {{"a", 0}, {"b", 0}}), "sum");
    engine.register_command(new Wrapper(&subj, &Subject::multiply, {{"a", 1}, {"b", 1}, {"c", 1}}), "multiply");
    engine.register_command(new Wrapper(&subj, &Subject::power, {{"base", 2}, {"exponent", 3}}), "power");
    engine.register_command(new Wrapper(&subj, &Subject::is_divisible, {{"number", 10}, {"divisor", 2}}), "is_divisible");
    engine.register_command(new Wrapper(&subj, &Subject::generate_string, {{"count", 5}, {"symbol", static_cast<int>('*')}}), "generate_string");
    engine.register_command(new Wrapper(&subj, &Subject::average, {{"a", 0}, {"b", 0}}), "average");
    engine.register_command(new Wrapper(&subj, &Subject::maximum, {{"a", 0}, {"b", 0}, {"c", 0}}), "maximum");
    engine.register_command(new Wrapper(&subj, &Subject::concatenate, {{"a", 1}, {"b", 2}, {"c", 3}}), "concatenate");

    //тестирование всех функций
    EXPECT_EQ(std::any_cast<int>(engine.execute("sum", {{"a", 5}, {"b", 3}})), 8);
    EXPECT_EQ(std::any_cast<int>(engine.execute("multiply", {{"a", 2}, {"b", 3}, {"c", 4}})), 24);
    EXPECT_DOUBLE_EQ(std::any_cast<double>(engine.execute("power", {{"base", 2}, {"exponent", 3}})), 8.0);
    EXPECT_TRUE(std::any_cast<bool>(engine.execute("is_divisible", {{"number", 10}, {"divisor", 2}})));

    std::any str_result = engine.execute("generate_string", {{"count", 3}, {"symbol", static_cast<int>('A')}});
    EXPECT_EQ(std::any_cast<std::string>(str_result), "AAA");

    EXPECT_FLOAT_EQ(std::any_cast<float>(engine.execute("average", {{"a", 10}, {"b", 20}})), 15.0f);
    EXPECT_EQ(std::any_cast<int>(engine.execute("maximum", {{"a", 1}, {"b", 5}, {"c", 3}})), 5);
    EXPECT_EQ(std::any_cast<std::string>(engine.execute("concatenate", {{"a", 1}, {"b", 2}, {"c", 3}})), "123");
}

TEST(WrapperEngineTest, DefaultValues) {
    Subject subj;
    Engine engine;

    engine.register_command(new Wrapper(&subj, &Subject::sum, {{"a", 10}, {"b", 20}}), "sum");

    //без аргументов
    EXPECT_EQ(std::any_cast<int>(engine.execute("sum", {})), 30);

    //с одним аргументом
    EXPECT_EQ(std::any_cast<int>(engine.execute("sum", {{"a", 5}})), 25);
}

TEST(WrapperEngineTest, WrongCommand) {
    Engine engine;
    EXPECT_THROW(engine.execute("nonexistent", {}), std::invalid_argument);
}

TEST(WrapperEngineTest, CommandCount) {
    Subject subj;
    Engine engine;

    engine.register_command(new Wrapper(&subj, &Subject::sum, {}), "sum");
    engine.register_command(new Wrapper(&subj, &Subject::multiply, {}), "multiply");

    EXPECT_EQ(engine.command_count(), 2);
    EXPECT_TRUE(engine.has_command("sum"));
    EXPECT_FALSE(engine.has_command("nonexistent"));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}