#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <ircc/ircc.h>

TEST_CASE("c_string")
{
    size_t size;
    const char *resource = ircc_c_string("another_key", &size);
    CHECK_EQ(size, 15);
    CHECK_EQ(strcmp("HelloUnderWorld", resource), 0);
}

TEST_CASE("string")
{
    std::string resource = ircc_string("another_key");
    CHECK_EQ(resource.size(), 15);
    CHECK_EQ("HelloUnderWorld", resource);
}

TEST_CASE("vector")
{
    const char *out = "HelloUnderWorld";
    std::vector<uint8_t> resource = ircc_vector("another_key");
    std::vector<uint8_t> outvec = {out, out + strlen(out)};
    CHECK_EQ(resource.size(), 15);
    CHECK_EQ(outvec, resource);
}

TEST_CASE("pair")
{
    auto [resource, size] = ircc_pair("another_key");
    CHECK_EQ(size, 15);
    CHECK_EQ(strcmp("HelloUnderWorld", resource), 0);
}

TEST_CASE("image")
{
    auto [resource, size] = ircc_pair("/image");
    CHECK_EQ(size, 38905);
}

TEST_CASE("find all")
{
    SUBCASE("a")
    {
        auto [resource, size] = ircc_pair("/image");
        CHECK_NE(resource, nullptr);
        CHECK_EQ(size, 38905);
    }
    SUBCASE("b")
    {
        auto [resource, size] = ircc_pair("/hello");
        CHECK_NE(resource, nullptr);
        CHECK_EQ(size, 10);
    }
    SUBCASE("c")
    {
        auto [resource, size] = ircc_pair("another_key");
        CHECK_NE(resource, nullptr);
        CHECK_EQ(size, 15);
    }
}

TEST_CASE("directory syntax")
{
    SUBCASE("b")
    {
        auto [resource, size] = ircc_pair("/web/index.html");
        CHECK_NE(resource, nullptr);
        CHECK_EQ(size, 0);
    }
    SUBCASE("c")
    {
        auto [resource, size] = ircc_pair("/web/functions.json");
        CHECK_NE(resource, nullptr);
        CHECK_EQ(size, 0);
    }
}

TEST_CASE("missing key")
{
    size_t size = 123;
    CHECK_EQ(ircc_c_string("zzzz_missing", &size), nullptr);
    CHECK_EQ(size, 123);
    CHECK(ircc_string("zzzz_missing").empty());
    CHECK(ircc_vector("zzzz_missing").empty());

    auto [resource, pair_size] = ircc_pair("zzzz_missing");
    CHECK_EQ(resource, nullptr);
    CHECK_EQ(pair_size, 0);
}
