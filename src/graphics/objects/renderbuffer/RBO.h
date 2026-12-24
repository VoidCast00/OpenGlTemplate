#ifndef OPENGLTEMPLATE_RBO_H
#define OPENGLTEMPLATE_RBO_H

#include<glad/glad.h>
#include "util/non_copyable.h"
#include "graphics/objects/GLObject.h"

//@todo update to Direct State Access
//Render Buffer Object ======================



class RBO: GLObject
{
public:
    RBO();
    ~RBO();

};



#endif //OPENGLTEMPLATE_RBO_H
