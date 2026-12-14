/// @file phobos2390/tri/circle.h

#ifndef TRI_CIRCLE_H
#define TRI_CIRCLE_H

#include <glm/glm.hpp>
#include <ostream>

namespace tri
{

class circle
{
public:
    /// Creates class value
    circle(float radius, glm::vec3 center);

    /// Removes class value
    virtual ~circle();
    
    bool intersect(glm::vec3& ray, glm::vec3& ray_start);
    
    bool verbose_intersect(std::ostream& os, glm::vec3& ray, glm::vec3& ray_start);
private:
    struct Impl;
    Impl* m_p_impl;
};

}

#endif /* TRI_CIRCLE_H */
