/// @file phobos2390/tri/triangle.cpp

#include <phobos2390/tri/triangle.h>

namespace tri
{

struct triangle::Impl
{
public:
    glm::vec3 points[3];

    Impl(glm::vec3 a, glm::vec3 b, glm::vec3 c)
    : points()
    {
        points[0] = a;
        points[1] = b;
        points[2] = c;
    }

    virtual ~Impl(){}
    
    
};

triangle::triangle(glm::vec3 a, glm::vec3 b, glm::vec3 c)
    :m_p_impl(new Impl(a,b,c))
{
}

triangle::~triangle()
{
    delete m_p_impl;
    m_p_impl = 0;
}

glm::vec3 triangle::normal()
{
    return glm::cross( m_p_impl->points[1] - m_p_impl->points[0]
                     , m_p_impl->points[2] - m_p_impl->points[0]);
}

bool triangle::intersect(glm::vec3& ray, glm::vec3& ray_start)
{
    triangle intersect_face_ab(ray_start, m_p_impl->points[0], m_p_impl->points[1]);
    triangle intersect_face_bc(ray_start, m_p_impl->points[1], m_p_impl->points[2]);
    triangle intersect_face_ac(ray_start, m_p_impl->points[2], m_p_impl->points[0]);
    
    float dot_c = glm::dot(intersect_face_ab.normal(), ray);
    float dot_a = glm::dot(intersect_face_bc.normal(), ray);
    float dot_b = glm::dot(intersect_face_ac.normal(), ray);
    
    glm::vec3 in_front_a = m_p_impl->points[0] - ray_start;
    glm::vec3 in_front_b = m_p_impl->points[1] - ray_start;
    glm::vec3 in_front_c = m_p_impl->points[2] - ray_start;
    
    float dot_face_a = glm::dot(in_front_a, ray);
    float dot_face_b = glm::dot(in_front_b, ray);
    float dot_face_c = glm::dot(in_front_c, ray);
    
    bool inside = false;

    if((dot_face_a > 0)
     ||(dot_face_b > 0)
     ||(dot_face_c > 0))
    {
        if((dot_c <= 0)
         &&(dot_b <= 0)
         &&(dot_a <= 0))
        {
            inside = true;
        }
        if((dot_c >= 0)
         &&(dot_b >= 0)
         &&(dot_a >= 0))
        {
            inside = true;
        }
    }
    return inside;
}

bool triangle::verbose_intersect(std::ostream& os, glm::vec3& ray, glm::vec3& ray_start)
{
    triangle intersect_face_ab(ray_start, m_p_impl->points[0], m_p_impl->points[1]);
    triangle intersect_face_bc(ray_start, m_p_impl->points[1], m_p_impl->points[2]);
    triangle intersect_face_ac(ray_start, m_p_impl->points[2], m_p_impl->points[0]);
    
    float dot_c = glm::dot(intersect_face_ab.normal(), ray);
    float dot_a = glm::dot(intersect_face_bc.normal(), ray);
    float dot_b = glm::dot(intersect_face_ac.normal(), ray);
    
    bool inside = false;
    
    os << "Dot products: " << dot_a << " " << dot_b << " " << dot_c << std::endl;
    glm::vec3 in_front_a = m_p_impl->points[0] - ray_start;
    glm::vec3 in_front_b = m_p_impl->points[1] - ray_start;
    glm::vec3 in_front_c = m_p_impl->points[2] - ray_start;
    
    float dot_face_a = glm::dot(in_front_a, ray);
    float dot_face_b = glm::dot(in_front_b, ray);
    float dot_face_c = glm::dot(in_front_c, ray);
    os << "Front face dot products: " << dot_face_a << " " << dot_face_b << " " << dot_face_c << std::endl;
    
    return intersect(ray, ray_start);
}

}
