

#ifndef OPENGLTEMPLATE_GLOBJECT_H
#define OPENGLTEMPLATE_GLOBJECT_H
#include "glad/glad.h"
#include "util/non_copyable.h"
class GLObject : non_copyable
{

protected:
    GLuint ID{};
public:
    [[nodiscard]] GLuint getID()const {return ID;} // warn the user when the output is not used

};

#endif //OPENGLTEMPLATE_GLOBJECT_H
