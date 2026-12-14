/// @file phobos2390/tri/triangle.h

#include <glm/glm.hpp>
#include <ostream>

#ifndef TRI_TRIANGLE_H
#define TRI_TRIANGLE_H

namespace tri
{

class triangle
{
public:
    /// Creates class value
    triangle(glm::vec3 a, glm::vec3 b, glm::vec3 c);

    /// Removes class value
    virtual ~triangle();
    
    glm::vec3 normal();
    
    bool intersect(glm::vec3& ray, glm::vec3& ray_start);
    
    bool verbose_intersect(std::ostream& os, glm::vec3& ray, glm::vec3& ray_start);
private:
    struct Impl;
    Impl* m_p_impl;
};

}

#endif /* TRI_TRIANGLE_H */
