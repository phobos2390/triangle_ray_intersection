/* 
 * File:   hex_grid_demo.cpp
 * Author: James
 *
 * Created on August 29, 2020, 9:27 PM
 */

#include <iostream>
#include <sdl2/SDL.h>
#include <glm/glm.hpp>
#include <sdl2/SDL_opengl.h>
#include <phobos2390/tri/triangle.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>

void get_vec(char* arg, glm::vec3& v)
{
    sscanf(arg,"(%f,%f,%f)", &v.x, &v.y, &v.z);
}

int main(int argc, char** argv) 
{
    SDL_Window * p_window = NULL;
    SDL_Renderer * p_renderer = NULL;
    int32_t error = 0;
    
    if (argc > 3)
    {
        error = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER);
    
        if(error == 0)
        {
            p_window = SDL_CreateWindow( "Triangle Intersect Demo"
                                       , SDL_WINDOWPOS_UNDEFINED
                                       , SDL_WINDOWPOS_UNDEFINED
                                       , 500
                                       , 500
                                       , SDL_WINDOW_OPENGL);
            
            
            // Create an OpenGL context associated with the window.
            SDL_GLContext glcontext = SDL_GL_CreateContext(p_window);

            // now you can make GL calls.
            glClearColor(0,0,0,1);
            glClear(GL_COLOR_BUFFER_BIT);
            SDL_GL_SwapWindow(p_window);

            glDepthMask(GL_TRUE);
            glClearDepth(1.0f);

            glEnable(GL_DEPTH_TEST);
            glDepthFunc(GL_LEQUAL);
            
            glViewport(0,0,500,500);

            
//            glFrustum(90, 1, .25, 100);
//            gluPerspective(90, 1, .25, 100);
            
            bool continuing = true;
            
            SDL_Event event;
            event.type = 0;
            
            
            glm::vec3 test_triangle[] = {
                glm::vec3(0, 0, 0),
                glm::vec3(0, 0, 0),
                glm::vec3(0, 0, 0)
            };

            get_vec(argv[1], test_triangle[0]);
            get_vec(argv[2], test_triangle[1]);
            get_vec(argv[3], test_triangle[2]);
            
            tri::triangle example ( test_triangle[0]
                                  , test_triangle[1]
                                  , test_triangle[2]);
            
            glm::vec3 p(0,0,1.0);
            
            glm::vec3 u(0,1.0,0);
            
            float min_angle_rad = glm::pi<float>()/256.0;
            
            glm::quat q(0,glm::vec3(0,0,1.0));
            glm::quat horizon_pos  = glm::angleAxis( min_angle_rad,glm::fvec3(0,1.0,0));
            glm::quat vertical_pos = glm::angleAxis( min_angle_rad,glm::fvec3(1.0,0,0));
            glm::quat horizon_neg  = glm::angleAxis(-min_angle_rad,glm::fvec3(0,1.0,0));
            glm::quat vertical_neg = glm::angleAxis(-min_angle_rad,glm::fvec3(1.0,0,0));
            bool state = false;
            
            uint32_t index = 0;
            
            while(continuing)
            {
                while(SDL_PollEvent(&event)) 
                {
                    if (event.type == SDL_QUIT) 
                    {
                        printf("SDL_QUIT\n");
                        continuing = false;
                    }
                    else if(event.type == SDL_KEYDOWN)
                    {
                        glm::vec3 x = q * glm::vec3(1.0/32.0,0,0);
                        x.y = 0;
                        glm::vec3 z = q * glm::vec3(0,0,1.0/32.0);
                        z.y = 0;
                        switch(event.key.keysym.scancode)
                        {
                            case SDL_SCANCODE_I:
                                q *= vertical_neg;
                                break;
                            case SDL_SCANCODE_K:
                                q *= vertical_pos;
                                break;
                            case SDL_SCANCODE_J:
                                q *= horizon_neg;
                                break;
                            case SDL_SCANCODE_L:
                                q *= horizon_pos;
                                break;
                            case SDL_SCANCODE_UP:
                            case SDL_SCANCODE_W:
                                p -= z;
                                break;
                            case SDL_SCANCODE_DOWN:
                            case SDL_SCANCODE_S:
                                p += z;
                                break;
                            case SDL_SCANCODE_LEFT:
                            case SDL_SCANCODE_A:
                                p -= x;
                                break;
                            case SDL_SCANCODE_RIGHT:
                            case SDL_SCANCODE_D:
                                p += x;
                                break;
                            case SDL_SCANCODE_ESCAPE:
                                printf("SDL_QUIT\n");
                                continuing = false;
                                break;
                            default:
                                break;
                        }
                        glm::vec3 c = q * glm::vec3(0,0,-1.0);
                        std::cout << "(" << p.x << "," << p.y << "," << p.z << ")";
                        std::cout << "(" << c.x << "," << c.y << "," << c.z << ")\n";
                        fflush(stdout);
                    }
                }
                
//                index = (index + 1) % 100;
//                
//                if(index == 0)
//                {
//                    state = !state;
//                }
                
                glm::vec3 z = q * glm::vec3(0,0,-1.0);
                
                if(example.intersect(z, p))
                {
                    glColor3f(0,0,1);
                }
                else
                {
                    glColor3f(232.0/255,12.0/255,45.0/255);
                }
                
                glClearColor(0,0,0,1);
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT |
                        GL_ACCUM_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
                
                glMatrixMode(GL_PROJECTION);

                glLoadMatrixd(glm::value_ptr(glm::perspective(90.0, 1.0, 0.25, 10.0)));
//            glMultMatrixd(glm::value_ptr(glm::frustum(-10.0, 10.0, -10.0, 10.0, 0.25, 10.0)));

                glMatrixMode(GL_MODELVIEW);

                glLoadMatrixf(glm::value_ptr(glm::lookAt(p + q * glm::vec3(0,0,1.0), p, u)));
                
                glBegin(GL_POLYGON);
                for(uint32_t i = 0; i < 3; i++)
                {
                    glVertex3f( test_triangle[i].x
                              , test_triangle[i].y
                              , test_triangle[i].z);
                }
                glEnd();
                
                glm::vec3 xoff(1.0/16,0,0);
                xoff = q * xoff;
                z = static_cast<float>(1.0/4) * z;
                
                glBegin(GL_LINES);
                glColor3f(0.775,0,0.125);
//                glVertex3f(i.x,i.y,i.z);
                glVertex3f(z.x+p.x,z.y+(1.0/16)+p.y,z.z+p.z);
                glVertex3f(z.x+p.x,z.y-(1.0/16)+p.y,z.z+p.z);
                glVertex3f(z.x+p.x-xoff.x,z.y+p.y,z.z+p.z);
                glVertex3f(z.x+p.x+xoff.x,z.y+p.y,z.z+p.z);
                glEnd();

                glFlush();
                SDL_GL_SwapWindow(p_window);
                
                SDL_Delay(10);
                
            }
            // Once finished with OpenGL functions, the SDL_GLContext can be deleted.
            SDL_GL_DeleteContext(glcontext);          
        }
        else
        {
            SDL_Log("Error: %s\n", SDL_GetError());
        }
    }
    else
    {
        std::cout << "Usage: ./demo '(1,2,2)' '(2,1,3)' '(7,2,1)'\n";
    }
    return 0;
}

