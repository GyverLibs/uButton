#pragma once
#include <Arduino.h>

// добавляет настройки каждому экземпляру класса
// #define UB_RUNTIME_SETTINGS

#ifndef UB_DEB_TIME
#define UB_DEB_TIME 50  // дебаунс
#endif

#ifndef UB_HOLD_TIME
#define UB_HOLD_TIME 600  // время до перехода в состояние "удержание"
#endif

#ifndef UB_STEP_TIME
#define UB_STEP_TIME 400  // время до перехода в состояние "импульсное удержание"
#endif

#ifndef UB_STEP_PRD
#define UB_STEP_PRD 200  // период импульсов
#endif

#ifndef UB_CLICK_TIME
#define UB_CLICK_TIME 500  // ожидание кликов
#endif

#ifndef UB_TOUT_TIME
#define UB_TOUT_TIME 3000  // таймаут после взаимодействия (событие "таймаут")
#endif

class uButtonVirt {
   public:
    enum State : uint8_t {
        Idle,          // простаивает [состояние]
        Press,         // нажатие [событие]
        Click,         // клик (отпущено до удержания) [событие]
        WaitHold,      // ожидание удержания [состояние]
        Hold,          // удержание [событие]
        ReleaseHold,   // отпущено до импульсов [событие]
        WaitStep,      // ожидание импульсов [состояние]
        Step,          // импульс [событие]
        WaitNextStep,  // ожидание следующего импульса [состояние]
        ReleaseStep,   // отпущено после импульсов [событие]
        Release,       // отпущено (в любом случае) [событие]
        WaitClicks,    // ожидание кликов [состояние]
        Clicks,        // клики [событие]
        WaitTimeout,   // ожидание таймаута [состояние]
        Timeout,       // таймаут [событие]
        SkipEvents,    // пропускает события [событие]
    };

    uButtonVirt() : _press(0), _steps(0), _state(State::Idle), _clicks(0) {}

#ifdef UB_RUNTIME_SETTINGS
    void setDebTime(uint16_t ms) { _debTime = _packTime<_DEB_SH>(ms); }
    void setHoldTime(uint16_t ms) { _holdTime = _packTime<_HOLD_SH>(ms); }
    void setStepTime(uint16_t ms) { _stepTime = _packTime<_STEP_T_SH>(ms); }
    void setStepPrd(uint16_t ms) { _stepPrd = _packTime<_STEP_P_SH>(ms); }
    void setClickTime(uint16_t ms) { _clickTime = _packTime<_CLICK_SH>(ms); }
    void setTimeout(uint16_t ms) { _toutTime = _packTime<_TOUT_SH>(ms); }

    uint16_t getDebTime() const { return _unpackTime<_DEB_SH>(_debTime); }
    uint16_t getHoldTime() const { return _unpackTime<_HOLD_SH>(_holdTime); }
    uint16_t getStepTime() const { return _unpackTime<_STEP_T_SH>(_stepTime); }
    uint16_t getStepPrd() const { return _unpackTime<_STEP_P_SH>(_stepPrd); }
    uint16_t getClickTime() const { return _unpackTime<_CLICK_SH>(_clickTime); }
    uint16_t getTimeout() const { return _unpackTime<_TOUT_SH>(_toutTime); }
#else
    uint16_t getDebTime() const { return UB_DEB_TIME; }
    uint16_t getHoldTime() const { return UB_HOLD_TIME; }
    uint16_t getStepTime() const { return UB_STEP_TIME; }
    uint16_t getStepPrd() const { return UB_STEP_PRD; }
    uint16_t getClickTime() const { return UB_CLICK_TIME; }
    uint16_t getTimeout() const { return UB_TOUT_TIME; }
#endif

    // сбросить состояние (принудительно закончить обработку)
    void reset() {
        _state = State::Idle;
        _clicks = 0;
        _steps = 0;
    }

    // игнорировать все события до отпускания кнопки
    void skipEvents() {
        if (pressing()) _state = State::SkipEvents;
    }

    // кнопка нажата [событие]
    bool press() {
        return _state == State::Press;
    }
    bool press(uint8_t clicks) {
        return _clicks == clicks && press();
    }

    // клик по кнопке (отпущена без удержания) [событие]
    bool click() {
        return _state == State::Click;
    }
    bool click(uint8_t clicks) {
        return _clicks == clicks && click();
    }

    // кнопка была удержана (больше таймаута) [событие]
    bool hold() {
        return _state == State::Hold;
    }
    bool hold(uint8_t clicks) {
        return _clicks == clicks && hold();
    }

    // кнопка отпущена после удержания [событие]
    bool releaseHold() {
        return _state == State::ReleaseHold;
    }
    bool releaseHold(uint8_t clicks) {
        return _clicks == clicks && releaseHold();
    }

    // импульсное удержание [событие]
    bool step() {
        return _state == State::Step;
    }
    bool step(uint8_t clicks) {
        return _clicks == clicks && step();
    }

    // кнопка отпущена после импульсного удержания [событие]
    bool releaseStep() {
        return _state == State::ReleaseStep;
    }
    bool releaseStep(uint8_t clicks) {
        return _clicks == clicks && releaseStep();
    }

    // кнопка отпущена после удержания или импульсного удержания [событие]
    bool releaseHoldStep() {
        return _state == State::ReleaseStep || _state == State::ReleaseHold;
    }
    bool releaseHoldStep(uint8_t clicks) {
        return _clicks == clicks && releaseHoldStep();
    }

    // кнопка отпущена (в любом случае) [событие]
    bool release() {
        return _state == State::Release;
    }
    bool release(uint8_t clicks) {
        return _clicks == clicks && release();
    }

    // зафиксировано несколько кликов [событие]
    bool hasClicks() {
        return _state == State::Clicks;
    }
    bool hasClicks(uint8_t clicks) {
        return _clicks == clicks && hasClicks();
    }

    // вышел таймаут [событие]
    bool timeout() {
        return _state == State::Timeout;
    }

    // вышел таймаут после взаимодействия с кнопкой
    __attribute__((deprecated("Use timeout() with UB_TOUT_TIME or setTimeout()"))) bool timeout(uint16_t ms) {
        if (_state == State::WaitTimeout && _getTime() >= ms) _state = State::Timeout;
        return timeout();
    }

    // кнопка зажата (между press() и release()) [состояние]
    bool pressing() {
        switch (_state) {
            case State::Press:
            case State::WaitHold:
            case State::Hold:
            case State::WaitStep:
            case State::Step:
            case State::WaitNextStep:
            case State::SkipEvents:
                return true;

            default:
                return false;
        }
    }
    bool pressing(uint8_t clicks) {
        return _clicks == clicks && pressing();
    }

    // кнопка удерживается (после hold()) [состояние]
    bool holding() {
        switch (_state) {
            case State::Hold:
            case State::WaitStep:
            case State::Step:
            case State::WaitNextStep:
                return true;

            default: return false;
        }
    }
    bool holding(uint8_t clicks) {
        return _clicks == clicks && holding();
    }

    // кнопка удерживается (после step()) [состояние]
    bool stepping() {
        switch (_state) {
            case State::Step:
            case State::WaitNextStep:
                return true;

            default: return false;
        }
    }
    bool stepping(uint8_t clicks) {
        return _clicks == clicks && stepping();
    }

    // кнопка ожидает повторных кликов (между click() и hasClicks()) [состояние]
    bool waiting() {
        return _state == State::WaitClicks;
    }

    // идёт обработка кнопки, withTimeout учитывает ожидание и событие таймаута [состояние]
    bool busy(bool withTimeout = true) {
        return _state != State::Idle && (withTimeout || (_state != State::WaitTimeout && _state != State::Timeout));
    }

    // время, которое кнопка удерживается (с начала нажатия), мс
    uint16_t pressFor() {
        switch (_state) {
            case State::WaitHold:
                return _getTime();

            case State::Hold:
            case State::WaitStep:
            case State::Step:
            case State::WaitNextStep:
                return getHoldTime() + holdFor();

            default: return 0;
        }
    }

    // кнопка удерживается дольше чем (с начала нажатия), мс [состояние]
    bool pressFor(uint16_t ms) {
        return pressFor() >= ms;
    }

    // время, которое кнопка удерживается (с начала удержания), мс
    uint16_t holdFor() {
        switch (_state) {
            case State::WaitStep:
                return _getTime();

            case State::Step:
            case State::WaitNextStep:
                return getStepTime() + stepFor();

            default: return 0;
        }
    }

    // кнопка удерживается дольше чем (с начала удержания), мс [состояние]
    bool holdFor(uint16_t ms) {
        return holdFor() >= ms;
    }

    // время, которое кнопка удерживается (с начала степа), мс
    uint16_t stepFor() {
        switch (_state) {
            case State::Step:
            case State::WaitNextStep:
                return _steps * getStepPrd() + _getTime();

            default: return 0;
        }
    }

    // кнопка удерживается дольше чем (с начала степа), мс [состояние]
    bool stepFor(uint16_t ms) {
        return stepFor() >= ms;
    }

    // получить текущее состояние
    State getState() {
        return State(_state);
    }

    // получить количество кликов
    uint8_t getClicks() {
        return _clicks;
    }

    // получить количество степов
    uint8_t getSteps() {
        return _steps;
    }

    // кнопка нажата в прерывании
    void pressISR() {
        _press = 1;
        _deb = millis();
    }

    // обработка с антидребезгом. Вернёт true при смене состояния
    bool poll(bool pressed) {
        if (_press == pressed) {
            _deb = 0;
        } else {
            if (!getDebTime()) _press = pressed;
            else if (!_deb) _deb = millis();
            else if (uint8_t(uint8_t(millis()) - _deb) >= getDebTime()) _press = pressed;
        }
        return pollRaw(_press);
    }

    // обработка. Вернёт true при смене состояния
    bool pollRaw(bool pressed) {
        State pstate = State(_state);

        switch (_state) {
            case State::Idle:
                if (pressed) _state = State::Press;
                break;

            case State::Press:
                _state = State::WaitHold;
                _resetTime();
                break;

            case State::WaitHold:
                if (!pressed) {
                    _state = State::Click;
                    if (_clicks < _UB_MAX_CLICKS) ++_clicks;
                } else if (_getTime() >= getHoldTime()) {
                    _state = State::Hold;
                    _resetTime();
                }
                break;

            case State::Hold:
                _state = State::WaitStep;
                break;

            case State::WaitStep:
                if (!pressed) _state = State::ReleaseHold;
                else if (_getTime() >= getStepTime()) {
                    _state = State::Step;
                    _resetTime();
                }
                break;

            case State::Step:
                _state = State::WaitNextStep;
                break;

            case State::WaitNextStep:
                if (!pressed) _state = State::ReleaseStep;
                else if (_getTime() >= getStepPrd()) {
                    _state = State::Step;
                    if (_steps < _UB_MAX_STEPS) ++_steps;
                    _resetTime();
                }
                break;

            case State::SkipEvents:
                if (!pressed) _state = State::Release;
                break;

            case State::ReleaseHold:
            case State::ReleaseStep:
                _state = State::Release;
                _clicks = 0;
                break;

            case State::Click:
                _state = State::Release;
                break;

            case State::Release:
                _steps = 0;
                _state = _clicks ? State::WaitClicks : _endState();
                _resetTime();
                break;

            case State::WaitClicks:
                if (pressed) _state = State::Press;
                else if (_getTime() >= getClickTime()) {
                    _state = State::Clicks;
                    _resetTime();
                }
                break;

            case State::Clicks:
                _clicks = 0;
                _state = _endState();
                break;

            case State::WaitTimeout:
                if (pressed) _state = State::Press;
                else if (!getTimeout()) _state = State::Idle;
                else if (_getTime() >= getTimeout()) _state = State::Timeout;
                break;

            case State::Timeout:
                _state = State::Idle;
                break;
        }

        return pstate != _state;
    }

   protected:
    void skipToTimeout() {
        _resetTime();
        _state = _endState();
    }
    void skipToRelease() {
        _state = State::SkipEvents;
    }

   protected:
    static constexpr uint8_t _UB_MAX_CLICKS = (1 << 4) - 1;
    static constexpr uint8_t _UB_MAX_STEPS = (1 << 7) - 1;

    uint16_t _tmr = 0;
    uint8_t _deb = 0;

    uint8_t _press : 1;
    uint8_t _steps : 7;

    uint8_t _state : 4;
    uint8_t _clicks : 4;

#ifdef UB_RUNTIME_SETTINGS
    uint8_t _debTime = _packTime<_DEB_SH>(UB_DEB_TIME);
    uint8_t _holdTime = _packTime<_HOLD_SH>(UB_HOLD_TIME);
    uint8_t _stepTime = _packTime<_STEP_T_SH>(UB_STEP_TIME);
    uint8_t _stepPrd = _packTime<_STEP_P_SH>(UB_STEP_PRD);
    uint8_t _clickTime = _packTime<_CLICK_SH>(UB_CLICK_TIME);
    uint8_t _toutTime = _packTime<_TOUT_SH>(UB_TOUT_TIME);
#endif

   private:
    uint16_t _getTime() {
        return uint16_t(millis()) - _tmr;
    }
    void _resetTime() {
        _tmr = millis();
    }
    State _endState() {
        return getTimeout() ? State::WaitTimeout : State::Idle;
    }

    template <uint8_t shift>
    static constexpr uint8_t _packTime(uint16_t ms) {
        return ms > (255u << shift) ? 255 : (ms ? ((ms - 1) >> shift) + 1 : 0);
    }

    template <uint8_t shift>
    static constexpr uint16_t _unpackTime(uint8_t value) {
        return uint16_t(value) << shift;
    }

    static constexpr uint8_t _DEB_SH = 0;
    static constexpr uint8_t _HOLD_SH = 5;
    static constexpr uint8_t _STEP_T_SH = 5;
    static constexpr uint8_t _STEP_P_SH = 5;
    static constexpr uint8_t _CLICK_SH = 5;
    static constexpr uint8_t _TOUT_SH = 8;
};
