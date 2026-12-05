#include "P2MoverForDPad.h"
#include "P2GamePad.h"
#include "P2MoverForPosition.h"

ZF_NAMESPACE_GLOBAL_BEGIN

ZFOBJECT_REGISTER(P2MoverForDPad)

void P2MoverForDPad::p2_extAttach(ZF_IN P2Body *owner, ZF_IN_OUT zfbool &listenOnUpdate) {
    zfsuper::p2_extAttach(owner, listenOnUpdate);
    listenOnUpdate = zftrue;
    _moving = zffalse;
}
void P2MoverForDPad::p2_extDetach(ZF_IN P2Body *owner) {
    if(_moving) {
        _moving = zffalse;
        P2MoverForPosition *mover = owner->p2_extCheck<P2MoverForPosition>();
        if(owner) {
            mover->p2_moveByVelocity(ZFUIPointZero());
        }
    }
    zfsuper::p2_extDetach(owner);
}
void P2MoverForDPad::p2_extUpdate(ZF_IN P2Body *owner) {
    zfsuper::p2_extUpdate(owner);
    ZFUIPoint vec = ZFUIPointZero();
    {
        zfindex padIndex = this->p2_gamePadIndex();
        vec.x = P2GamePadValue(v_P2GamePadButton::e_LStickX, padIndex);
        if(P2GamePadPressed(v_P2GamePadButton::e_DPadL, padIndex)) {
            if(!P2GamePadPressed(v_P2GamePadButton::e_DPadR, padIndex)) {
                vec.x = -1;
            }
        }
        else if(P2GamePadPressed(v_P2GamePadButton::e_DPadR, padIndex)) {
            vec.x = 1;
        }
        vec.y = P2GamePadValue(v_P2GamePadButton::e_LStickY, padIndex);
        if(P2GamePadPressed(v_P2GamePadButton::e_DPadB, padIndex)) {
            if(!P2GamePadPressed(v_P2GamePadButton::e_DPadT, padIndex)) {
                vec.y = -1;
            }
        }
        else if(P2GamePadPressed(v_P2GamePadButton::e_DPadT, padIndex)) {
            vec.y = 1;
        }
        if(vec != ZFUIPointZero()) {
            vec = ZFUIPointWithLength(vec, this->p2_velocity() > 0 ? this->p2_velocity() : (zffloat)1);
        }
    }

    if(vec != ZFUIPointZero()) {
        P2MoverForPosition *mover = owner->p2_extAccess<P2MoverForPosition>();
        if(!_moving) {
            _moving = zftrue;
            mover->p2_easeInFrame(this->p2_easeInFrame());
            mover->p2_easeOutFrame(this->p2_easeOutFrame());
        }
        mover->p2_moveByVelocity(vec);
    }
    else {
        if(_moving) {
            _moving = zffalse;
            owner->p2_extAccess<P2MoverForPosition>()->p2_moveByVelocity(ZFUIPointZero());
        }
    }
}

ZF_NAMESPACE_GLOBAL_END

