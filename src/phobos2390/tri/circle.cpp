/// @file phobos2390/tri/circle.cpp

#include <phobos2390/tri/circle.h>
//#include <glm/detail/func_geometric.hpp>

namespace tri
{

struct circle::Impl
{
public:
    float m_radius;
    glm::vec3 m_center;
    
    Impl(float radius, glm::vec3 center)
    : m_radius(radius)
    , m_center(center)
    {
    }
    
    virtual ~Impl(){}
};

circle::circle(float radius, glm::vec3 center)
    :m_p_impl(new Impl(radius, center))
{
}

circle::~circle()
{
    delete m_p_impl;
    m_p_impl = 0;
}

bool circle::intersect(glm::vec3& ray, glm::vec3& ray_start)
{
    glm::vec3 center_diff = m_p_impl->m_center - ray_start;
    
    glm::vec3 sin_vec = glm::cross(center_diff, ray);
    
    float sin_sqr = glm::dot(sin_vec, sin_vec);
    
    float ray_dist_sqr = glm::dot(ray, ray);
    
    float radius_sqr = m_p_impl->m_radius * m_p_impl->m_radius;
    
    // ray
    // ---   = r_h
    // |ray|
    // |r_h x c_d| = |c_d| * sin(a)
    // |ray x c_d| = |ray| * |c_d| * sin(a)
    // |ray x c_d|^2 = |ray|^2 * |c_d|^2 * sin^2(a)
    // |c_d| * sin(a) <= radius
    // (|c_d| * sin(a))^2 <= radius ^ 2
    // |ray x c_d|^2 <= radius ^ 2 * |ray|^2
    
    return sin_sqr <= (radius_sqr * ray_dist_sqr);
}
    
bool circle::verbose_intersect(std::ostream& os, glm::vec3& ray, glm::vec3& ray_start)
{
    glm::vec3 center_diff = m_p_impl->m_center - ray_start;
    
    glm::vec3 sin_vec = glm::cross(center_diff, ray);
    
    float sin_sqr = glm::dot(sin_vec, sin_vec);
    
    float ray_dist_sqr = glm::dot(ray, ray);
    
    float radius_sqr = m_p_impl->m_radius * m_p_impl->m_radius;
    
    os << "|ray x c_d|^2 <= radius^2 * |ray|^2\n"
       << sin_sqr << " " << radius_sqr << " " << ray_dist_sqr << "\n";

    return intersect(ray, ray_start);
}

}
