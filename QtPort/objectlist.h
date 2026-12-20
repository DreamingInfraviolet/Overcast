#ifndef OBJECTLIST_H
#define OBJECTLIST_H

#include <forward_list>
#include "Actor/object3D.h"
#include "Actor/camera.h"

#include <forward_list>
#include "Actor/object3D.h"
#include "Actor/camera.h"

class Object3DInstanceList
{
private:
    unsigned int elementCount;
    std::forward_list<Object3DInstance*> list;

public:

    Object3DInstanceList ();
    ~Object3DInstanceList ();

    void add  (Object3DInstance*);
    void operator += (Object3DInstance*);

    void removeLast ();

    unsigned int size ();

    void render (Camera*);

    void deleteAll ();
};



class Object3DList
{
private:
    unsigned int elementCount;
    std::forward_list<Object3D*> list;

public:

    Object3DList ();
    ~Object3DList ();

    void add  (Object3D*);
    void operator += (Object3D*);

    void removeLast ();

    unsigned int size ();

    void render (Camera*);

    void deleteAll ();
};


#endif // OBJECTLIST_H
