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
            
            glm::vec3 o(0,0,0);
            glm::vec3 p(0,0,1.0);
            glm::vec3 u(0,1,0);

            tri::triangle example ( test_triangle[0]
                                  , test_triangle[1]
                                  , test_triangle[2]);
            
            glm::vec3 i(0,0,1.0);
            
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
                        switch(event.key.keysym.scancode)
                        {
                            case SDL_SCANCODE_UP:
                            case SDL_SCANCODE_W:
                                i.y += 1.0/64;
                                break;
                            case SDL_SCANCODE_DOWN:
                            case SDL_SCANCODE_S:
                                i.y -= 1.0/64;
                                break;
                            case SDL_SCANCODE_LEFT:
                            case SDL_SCANCODE_A:
                                i.x += 1.0/64;
                                break;
                            case SDL_SCANCODE_RIGHT:
                            case SDL_SCANCODE_D:
                                i.x -= 1.0/64;
                                break;
                            default:
                                break;
                        }
                        std::cout << "(" << i.x << "," << i.y << "," << i.z << ")\n";
                        fflush(stdout);
                    }
                }
                
//                index = (index + 1) % 100;
//                
//                if(index == 0)
//                {
//                    state = !state;
//                }
                
                if(example.intersect(i, o))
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

                glLoadMatrixf(glm::value_ptr(glm::lookAt(o, p, u)));
                
                glBegin(GL_POLYGON);
                for(uint32_t i = 0; i < 3; i++)
                {
                    glVertex3f( test_triangle[i].x
                              , test_triangle[i].y
                              , test_triangle[i].z);
                }
                glEnd();
                
                glBegin(GL_LINES);
                glColor3f(0.775,0,0.125);
//                glVertex3f(i.x,i.y,i.z);
                glVertex3f(i.x,i.y+0.5,i.z);
                glVertex3f(i.x,i.y-0.5,i.z);
                glVertex3f(i.x-0.5,i.y,i.z);
                glVertex3f(i.x+0.5,i.y,i.z);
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

