#include "P2MoverForPosition.h"

ZF_NAMESPACE_GLOBAL_BEGIN

ZFOBJECT_REGISTER(P2MoverForPosition)

ZFPROPERTY_ON_UPDATE_DEFINE(P2MoverForPosition, zfindex, p2_easeInFrame) {
    if(propertyValue == zfindexMax()) {
        propertyValue = 0;
    }
}
ZFPROPERTY_ON_UPDATE_DEFINE(P2MoverForPosition, zfindex, p2_easeOutFrame) {
    if(propertyValue == zfindexMax()) {
        propertyValue = 0;
    }
}

ZFMETHOD_DEFINE_1(P2MoverForPosition, void, p2_moveByVelocity
        , ZFMP_IN(const ZFUIPoint &, v)
        ) {
    if(v != ZFUIPointZero()) {
        _moveByVelocity = zftrue;
        _moveByTarget = zffalse;
        _value = v;
    }
    else if(_moveByVelocity) {
        _value = v;
    }
}
ZFMETHOD_DEFINE_0(P2MoverForPosition, const ZFUIPoint &, p2_moveByVelocity) {
    return _moveByVelocity ? _value : ZFUIPointZero();
}

ZFMETHOD_DEFINE_2(P2MoverForPosition, void, p2_moveByTarget
        , ZFMP_IN(const ZFUIPoint &, v)
        , ZFMP_IN_OPT(zffloat, velocityMax, 20)
        ) {
    if(v != P2PointMax()) {
        _moveByVelocity = zffalse;
        _moveByTarget = zftrue;
        _value = v;
        _valueTmp.x = velocityMax > 0 ? velocityMax : (zffloat)1;
    }
    else if(_moveByTarget) {
        _moveByTarget = zffalse;
        _value = v;
        if(this->p2_ownerBody()) {
            this->p2_ownerBody()->p2_positionVelocityCur(ZFUIPointZero());
        }
    }
}
ZFMETHOD_DEFINE_0(P2MoverForPosition, const ZFUIPoint &, p2_moveByTarget) {
    return _moveByTarget ? _value : P2PointMax();
}
ZFMETHOD_DEFINE_0(P2MoverForPosition, zffloat, p2_moveByTargetVelocity) {
    return _moveByTarget ? _valueTmp.x : (zffloat)0;
}

void P2MoverForPosition::p2_extAttach(ZF_IN P2Body *owner, ZF_IN_OUT zfbool &listenOnUpdate) {
    zfsuper::p2_extAttach(owner, listenOnUpdate);
    listenOnUpdate = zftrue;
    _easeFrame = 0;
    _valueTmp = ZFUIPointZero();
}
void P2MoverForPosition::p2_extDetach(ZF_IN P2Body *owner) {
    if(_moveByVelocity || _moveByTarget) {
        _moveByVelocity = zffalse;
        _moveByTarget = zffalse;
        owner->p2_positionVelocityCur(ZFUIPointZero());
    }
    zfsuper::p2_extDetach(owner);
}
void P2MoverForPosition::p2_extUpdate(ZF_IN P2Body *owner) {
    zfsuper::p2_extUpdate(owner);

    if(_moveByVelocity) {
        ZFUIPoint vec = _value;
        ZFUIPoint cur = owner->p2_positionVelocityCur();
        if(vec.x == P2_MAX()) {
            if(zfmAbs(cur.x) < P2_MIN()) {
                vec.x = 0;
            }
            else {
                vec.x = cur.x;
            }
        }
        if(vec.y == P2_MAX()) {
            if(zfmAbs(cur.y) < P2_MIN()) {
                vec.x = 0;
            }
            else {
                vec.y = cur.y;
            }
        }

        zfint easeInFrame = (zfint)this->p2_easeInFrame();
        zfint easeOutFrame = (zfint)this->p2_easeOutFrame();
        if(vec.x != 0 || vec.y != 0) {
            _valueTmp.x = vec.x;
            _valueTmp.y = vec.y;
            if(easeInFrame != 0) {
                if(_easeFrame < 0) {
                    if(_easeFrame > -easeOutFrame) {
                        _easeFrame = easeInFrame * (-_easeFrame) / easeOutFrame;
                    }
                    else {
                        _easeFrame = easeInFrame;
                    }
                }
                else if(_easeFrame < easeInFrame) {
                    ++_easeFrame;
                }
            }
            if(easeInFrame != 0 && _easeFrame < easeInFrame) {
                this->p2_ownerBody()->p2_positionVelocityCur(ZFUIPointWithLengthScale(vec, zfm_sqrt((zffloat)_easeFrame / easeInFrame)));
            }
            else {
                this->p2_ownerBody()->p2_positionVelocityCur(vec);
            }
        }
        else {
            if(easeOutFrame != 0) {
                if(_easeFrame < 0) {
                    ++_easeFrame;
                }
                else {
                    if(_easeFrame < easeInFrame) {
                        _easeFrame = -easeOutFrame * _easeFrame / easeInFrame;
                    }
                    else {
                        _easeFrame = -easeOutFrame;
                    }
                }
            }
            if(_easeFrame != 0 && (_valueTmp.x || _valueTmp.y)) {
                vec.x = _valueTmp.x;
                vec.y = _valueTmp.y;
                if(easeOutFrame != 0) {
                    this->p2_ownerBody()->p2_positionVelocityCur(ZFUIPointWithLengthScale(vec, zfm_sqrt((zffloat)zfmAbs(_easeFrame) / easeOutFrame)));
                }
                else {
                    this->p2_ownerBody()->p2_positionVelocityCur(vec);
                }
            }
            else {
                _moveByVelocity = zffalse;
                this->p2_ownerBody()->p2_positionVelocityCur(ZFUIPointZero());
            }
        }
    }

    if(_moveByTarget) {
        ZFUIPoint pos = _value;
        ZFUIPoint cur = owner->p2_massPositionCur();
        zffloat velocity = _valueTmp.x;
        zfint easeInFrame = (zfint)this->p2_easeInFrame();
        zfint easeOutFrame = (zfint)this->p2_easeOutFrame();
        ZFUIPoint vPrev = owner->p2_positionVelocityCur();
        if(pos.x == P2_MAX()) {
            pos.x = cur.x;
        }
        if(pos.y == P2_MAX()) {
            pos.y = cur.y;
        }

        ZFUIPoint diff;
        diff.x = pos.x - cur.x;
        diff.y = pos.y - cur.y;
        { // stop cond
            zffloat tolerance = velocity / (easeOutFrame != 0 ? easeOutFrame : 1) / 3 / ZFGlobalTimerInterval();
            if(diff.x * diff.x + diff.y * diff.y < tolerance * tolerance) {
                _moveByTarget = zffalse;
                _easeFrame = 0;
                owner->p2_pos(pos);
                owner->p2_positionVelocityCur(ZFUIPointCreate(
                            _value.x != P2_MAX() ? (zffloat)0 : vPrev.x
                            , _value.y != P2_MAX() ? (zffloat)0 : vPrev.y
                            ));
            }
        }

        if(_moveByTarget) {
            if(_easeFrame > 0
                    && zfm_sqrt(diff.x * diff.x + diff.y * diff.y) < velocity * _easeFrame * ZFGlobalTimerInterval() / 1000
                    ) {
                _easeFrame = -_easeFrame;
            }
            if(_easeFrame < 0) {
                if(_easeFrame > -easeOutFrame) {
                    if(_easeFrame != -1) {
                        ++_easeFrame;
                    }
                }
                else {
                    _easeFrame = -easeOutFrame;
                }
            }
            else {
                if(_easeFrame < easeInFrame) {
                    ++_easeFrame;
                }
                if(easeInFrame != 0) {
                    velocity *= zfm_sqrt((zffloat)_easeFrame / easeInFrame);
                }
            }
            zffloat rvPrev = owner->p2_rotationVelocityCur();
            owner->p2_posTo((zftimet)(ZFGlobalTimerInterval() * zfmMax(1, zfmAbs(_easeFrame))), pos);
            owner->p2_rotationVelocityCur(rvPrev);
            ZFUIPoint vTmp = owner->p2_positionVelocityCur();
            if(vTmp.x * vTmp.x + vTmp.y * vTmp.y > velocity * velocity) {
                vTmp = ZFUIPointWithLength(vTmp, velocity);
                owner->p2_positionVelocityCur(ZFUIPointCreate(
                            _value.x != P2_MAX() ? vTmp.x : vPrev.x
                            , _value.y != P2_MAX() ? vTmp.y : vPrev.y
                            ));
            }
        }
    }
}

ZF_NAMESPACE_GLOBAL_END

