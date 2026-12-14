/// @file phobos2390/tri/test/triangle_test.cpp

#include <phobos2390/tri/triangle.h>
#include <catch2/catch.hpp>
#include <phobos2390/tri/triangle.h> // Testing include guard
#include <iostream>

using namespace tri;

TEST_CASE( "triangle_test", "stack" )
{
    glm::vec3 a;
    a.x = 0;
    a.y = 0;
    a.z = 1;
    glm::vec3 b;
    b.x = 0;
    b.y = 1;
    b.z = 1;
    glm::vec3 c;
    c.x = 1;
    c.y = 1;
    c.z = 1;
    triangle t(a,b,c);
}


TEST_CASE("triangle_test.intersect_ray.rudimentary", "rudimentary")
{
    glm::vec3 a;
    a.x = 0;
    a.y = 0;
    a.z = 1;
    glm::vec3 b;
    b.x = 0;
    b.y = 1;
    b.z = 1;
    glm::vec3 c;
    c.x = 1;
    c.y = 1;
    c.z = 1;
    triangle t(a,b,c);
    
    glm::vec3 ray_start;
    ray_start.x = 0;
    ray_start.y = 0;
    ray_start.z = 0;
    glm::vec3 ray_finish;
    ray_finish.x = 0.25;
    ray_finish.y = 0.5;
    ray_finish.z = 1;
    
    glm::vec3 ray = ray_finish - ray_start;
    
    triangle intersect_face_a(ray_start,b,c);
    triangle intersect_face_b(ray_start,c,a);
    triangle intersect_face_c(ray_start,a,b);
    
    float dot_c = glm::dot(intersect_face_c.normal(), ray);
    float dot_a = glm::dot(intersect_face_a.normal(), ray);
    float dot_b = glm::dot(intersect_face_b.normal(), ray);
    
    bool inside = false;
    
    if((dot_c < 0)
     &&(dot_b < 0)
     &&(dot_a < 0))
    {
        inside = true;
    }
    if((dot_c >= 0)
     &&(dot_b >= 0)
     &&(dot_a >= 0))
    {
        inside = true;
    }
    
    std::cout << "Dot products: " << dot_a << " " << dot_b << " " << dot_c << std::endl;
    
    REQUIRE( inside );
}

TEST_CASE("triangle_test.intersect_ray.member", "member")
{
    glm::vec3 a;
    a.x = 0;
    a.y = 0;
    a.z = 1;
    glm::vec3 b;
    b.x = 0;
    b.y = 1;
    b.z = 1;
    glm::vec3 c;
    c.x = 1;
    c.y = 1;
    c.z = 1;
    triangle t(a,b,c);
    
    glm::vec3 ray_start;
    ray_start.x = 0;
    ray_start.y = 0;
    ray_start.z = 0;
    glm::vec3 ray_finish;
    ray_finish.x = 0.25;
    ray_finish.y = 0.5;
    ray_finish.z = 1;
    
    glm::vec3 ray = ray_finish - ray_start;
    REQUIRE( t.verbose_intersect(std::cout, ray, ray_start) );
}

TEST_CASE("triangle_test.intersect_ray.array_member", "array_member" )
{
    glm::vec3 a;
    a.x = 0;
    a.y = 0;
    a.z = 1;
    glm::vec3 b;
    b.x = 0;
    b.y = 1;
    b.z = 1;
    glm::vec3 c;
    c.x = 1;
    c.y = 1;
    c.z = 1;
    triangle t(a,b,c);
    
    float x_arr [] = { -0.1, 0.0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1 };
    float y_arr [] = { -0.1, 0.0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1 };
    size_t x_arr_size = sizeof(x_arr) / sizeof(float);
    size_t y_arr_size = sizeof(y_arr) / sizeof(float);
    
    bool actual_result [x_arr_size][y_arr_size];
    bool check_ab_result [x_arr_size][y_arr_size];
    bool check_bc_result [x_arr_size][y_arr_size];
    bool check_ca_result [x_arr_size][y_arr_size];
    
    glm::vec3 ray_start;
    ray_start.x = 0;
    ray_start.y = 0;
    ray_start.z = 0;
    
    for(size_t i = 0; i < x_arr_size; i++)
    {
        for(size_t j = 0; j < y_arr_size; j++)
        {
            glm::vec3 ray_finish;
            ray_finish.x = x_arr[i];
            ray_finish.y = y_arr[j];
            ray_finish.z = 1;
            glm::vec3 ray = ray_finish - ray_start;
            std::cout << "(" << x_arr[i] << "," << y_arr[j] << ")\t"
                      << i << ", " << j << "\t";
            actual_result[i][j] = t.verbose_intersect(std::cout, ray, ray_start);
            
            triangle intersect_face_a(ray_start,b,c);
            triangle intersect_face_b(ray_start,c,a);
            triangle intersect_face_c(ray_start,a,b);

            float dot_c = glm::dot(intersect_face_c.normal(), ray);
            float dot_a = glm::dot(intersect_face_a.normal(), ray);
            float dot_b = glm::dot(intersect_face_b.normal(), ray);
            
            check_ab_result[i][j] = dot_c > 0;
            check_bc_result[i][j] = dot_a > 0;
            check_ca_result[i][j] = dot_b > 0;
        }
    }
    std::cout << "ab\n";
    for(size_t i = 0; i < y_arr_size; i++)
    {
        size_t i_r = y_arr_size - i - 1;
        std::cout << y_arr[i_r] << ":\t";
        for(size_t j = 0; j < x_arr_size; j++)
        {
            std::cout << check_ab_result[j][i_r] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "bc\n";
    for(size_t i = 0; i < y_arr_size; i++)
    {
        size_t i_r = y_arr_size - i - 1;
        std::cout << y_arr[i_r] << ":\t";
        for(size_t j = 0; j < x_arr_size; j++)
        {
            std::cout << check_bc_result[j][i_r] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "ca\n";
    for(size_t i = 0; i < y_arr_size; i++)
    {
        size_t i_r = y_arr_size - i - 1;
        std::cout << y_arr[i_r] << ":\t";
        for(size_t j = 0; j < x_arr_size; j++)
        {
            std::cout << check_ca_result[j][i_r] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "all together\n";
    for(size_t i = 0; i < y_arr_size; i++)
    {
        size_t i_r = y_arr_size - i - 1;
        std::cout << y_arr[i_r] << ":\t";
        for(size_t j = 0; j < x_arr_size; j++)
        {
            std::cout << actual_result[j][i_r] << " ";
        }
        std::cout << "\n";
    }
}

TEST_CASE("triangle_test.intersect_ray.non_perpindicular_triangle", "non_perpindicular_triangle")
{
    glm::vec3 a;
    a.x = -0.5;
    a.y = 0;
    a.z = 1.75;
    glm::vec3 b;
    b.x = 0;
    b.y = 1.5;
    b.z = .25;
    glm::vec3 c;
    c.x = 2;
    c.y = 1.5;
    c.z = 1;
    triangle t(a,b,c);
    
    float start_x = -1;
    float start_y = 0;
    float step_x = 0.1;
    float step_y = 0.1;
    size_t max_x = 20;
    size_t max_y = 20;
    bool intersect_map [max_x][max_y];
    
    glm::vec3 ray_start;
    ray_start.x = 0;
    ray_start.y = 0;
    ray_start.z = 0;
    
    for(size_t i = 0; i < max_x; i++)
    {
        for(size_t j = 0; j < max_y; j++)
        {
            glm::vec3 ray_finish;
            ray_finish.x = start_x + (i * step_x);
            ray_finish.y = start_y + (j * step_y);
            ray_finish.z = 0.25;
            glm::vec3 ray = ray_finish - ray_start;
            intersect_map[i][j] = t.verbose_intersect(std::cout, ray, ray_start);
        }
    }
    std::cout << "Intersection_map\n";
    for(size_t i = 0; i < max_y; i++)
    {
        size_t i_r = max_y - i - 1;
        std::cout << start_y + (i_r * step_y) << ":\t";
        for(size_t j = 0; j < max_x; j++)
        {
            std::cout << intersect_map[j][i_r] << " ";
        }
        std::cout << "\n";
    }
}