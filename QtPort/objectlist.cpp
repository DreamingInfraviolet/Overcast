#include "objectlist.h"


    Object3DInstanceList::Object3DInstanceList ()
    {
        elementCount  = 0;
    }

    Object3DInstanceList::~Object3DInstanceList ()
    {
        deleteAll ();
    }

    void Object3DInstanceList::add  (Object3DInstance* instance)
    {
        list.push_front (instance);
        ++elementCount;
    }
    void Object3DInstanceList::operator += (Object3DInstance* instance)
    {
        list.push_front (instance);
        ++elementCount;
    }

    void Object3DInstanceList::removeLast ()
    {
     list.pop_front ();
     --elementCount;
    }

    unsigned int Object3DInstanceList::size ()
    {
        return elementCount;
    }

    void Object3DInstanceList::render (Camera* camera)
    {
        std::forward_list<Object3DInstance*>::const_iterator end = list.end();
        for (std::forward_list<Object3DInstance*>::const_iterator it = list.begin(); it != end; ++it)
        {
            (*it)->draw(camera);
        }
    }

    //Dangerous: Parent is not told!
    void Object3DInstanceList::deleteAll ()
    {
        std::forward_list<Object3DInstance*>::const_iterator end = list.end();
        for (std::forward_list<Object3DInstance*>::const_iterator it = list.begin(); it != end; ++it)
        {
            delete (*it);
        }
    }









        Object3DList::Object3DList ()
    {
        elementCount  = 0;
    }

        Object3DList::~Object3DList ()
        {
            deleteAll ();
        }

    void Object3DList::add  (Object3D* instance)
    {
        list.push_front (instance);
        ++elementCount;
    }
    void Object3DList::operator += (Object3D* instance)
    {
        list.push_front (instance);
        ++elementCount;
    }

    void Object3DList::removeLast ()
    {
     list.pop_front ();
     --elementCount;
    }

    unsigned int Object3DList::size ()
    {
        return elementCount;
    }

    void Object3DList::render (Camera* camera)
    {
        std::forward_list<Object3D*>::const_iterator end = list.end();
        for (std::forward_list<Object3D*>::const_iterator it = list.begin(); it != end; ++it)
        {
            (*it)->drawAll(camera);
        }
    }

    //Dangerous: Parent is not told!
    void Object3DList::deleteAll ()
    {
        std::forward_list<Object3D*>::const_iterator end = list.end();
        for (std::forward_list<Object3D*>::const_iterator it = list.begin(); it != end; ++it)
        {
            (*it)->deleteAllInstances();
            delete (*it);
        }
    }
