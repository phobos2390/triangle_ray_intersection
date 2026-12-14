/// @file phobos2390/tri/test/circle_test.cpp

#include <phobos2390/tri/circle.h>
#include <catch2/catch.hpp>
#include <phobos2390/tri/circle.h> // Testing include guard
#include <iostream>

using namespace tri;

TEST_CASE( "circle_test", "stack" )
{
    glm::vec3 center(0,0,2);
    circle c(1, center);
}

TEST_CASE( "circle_test.intersect.edge", "intersect.edge" )
{
    glm::vec3 center(0,3,4);
    circle c(3, center);
    glm::vec3 ray_start(0,0,0);
    glm::vec3 ray_end(0,0,4);
    glm::vec3 ray = ray_end - ray_start;
    REQUIRE(c.verbose_intersect(std::cout, ray, ray_start));
}

TEST_CASE( "circle_test.intersect.edge_fail", "intersect.edge_fail" )
{
    glm::vec3 center(0,3,4);
    circle c(3, center);
    glm::vec3 ray_start(0,0,0);
    glm::vec3 ray_end(0,-0.125,4);
    glm::vec3 ray = ray_end - ray_start;
    REQUIRE(!c.verbose_intersect(std::cout, ray, ray_start));
}

TEST_CASE( "circle_test.intersect.edge_in", "intersect.edge_in" )
{
    glm::vec3 center(0,3,4);
    circle c(3, center);
    glm::vec3 ray_start(0,0,0);
    glm::vec3 ray_end(0,0.125,4);
    glm::vec3 ray = ray_end - ray_start;
    REQUIRE(c.verbose_intersect(std::cout, ray, ray_start));
}
