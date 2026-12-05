#include "P2MoverForTouch.h"
#include "P2MoverForPosition.h"
#include "P2WorldUIExt.h"

ZF_NAMESPACE_GLOBAL_BEGIN

ZFOBJECT_REGISTER(P2MoverForTouch)

void P2MoverForTouch::p2_extAttach(ZF_IN P2Body *owner, ZF_IN_OUT zfbool &listenOnUpdate) {
    zfsuper::p2_extAttach(owner, listenOnUpdate);
    listenOnUpdate = zftrue;

    zfself *ownerExt = this;
    ZFLISTENER_1(onTouch
            , zfweakT<zfself>, ownerExt
            ) {
    } {
        zfself *t = ownerExt;
        ZFUIMouseEvent *event = zfargs.param0();
        switch(event->mouseAction) {
            case v_ZFUIMouseAction::e_Down:
            case v_ZFUIMouseAction::e_Move: {
                P2World *world = t->p2_ownerWorld();
                P2MoverForPosition *mover = t->p2_ownerBody()->p2_extAccess<P2MoverForPosition>();
                if(event->mouseAction == v_ZFUIMouseAction::e_Down) {
                    t->_targetDownPos = t->p2_ownerBody()->p2_massPositionCur();
                    t->_touchDownPos = event->mousePoint;
                    mover->p2_easeInFrame(t->p2_easeInFrame());
                    mover->p2_easeOutFrame(t->p2_easeOutFrame());
                }
                ZFUIPoint target;
                if(t->p2_relativeMode()) {
                    target.x = t->_targetDownPos.x + (event->mousePoint.x - t->_touchDownPos.x) / world->p2_UIScale();
                    target.y = t->_targetDownPos.y - (event->mousePoint.y - t->_touchDownPos.y) / world->p2_UIScale();
                }
                else {
                    P2UIPointToWorldT(target, world, event->mousePoint);
                    target = ZFUIPointInc(target, t->p2_offset());
                }
                mover->p2_moveByTarget(target, t->p2_velocity());
                break;
            }
            case v_ZFUIMouseAction::e_Up:
            case v_ZFUIMouseAction::e_Cancel:
                break;
            default:
                break;
        }
    } ZFLISTENER_END()
    _onTouch = onTouch;
    this->p2_ownerWorld()->observerAdd(ZFUIView::E_ViewOnMouseEvent(), _onTouch);
}
void P2MoverForTouch::p2_extDetach(ZF_IN P2Body *owner) {
    if(_onTouch) {
        owner->p2_ownerWorld()->observerRemove(ZFUIView::E_ViewOnMouseEvent(), _onTouch);
        _onTouch = zfnull;
    }
    P2MoverForPosition *mover = owner->p2_extCheck<P2MoverForPosition>();
    if(mover) {
        mover->p2_moveByTarget(P2PointMax());
    }
    zfsuper::p2_extDetach(owner);
}

ZF_NAMESPACE_GLOBAL_END

