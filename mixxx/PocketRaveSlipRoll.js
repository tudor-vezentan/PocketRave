var PocketRaveSlipRoll = {};
PocketRaveSlipRoll.activeGroup = null;

PocketRaveSlipRoll.init = function () {};

PocketRaveSlipRoll.release = function () {
    var group = PocketRaveSlipRoll.activeGroup;
    PocketRaveSlipRoll.activeGroup = null;
    if (group !== null) {
        engine.setValue(group, "beatlooproll_0.5_activate", 0);
    }
};

PocketRaveSlipRoll.shutdown = PocketRaveSlipRoll.release;

PocketRaveSlipRoll.gesture = function (channel, control, value, status, group) {
    if (value === 0) {
        PocketRaveSlipRoll.release();
        return;
    }

    if (value !== 127 || PocketRaveSlipRoll.activeGroup !== null
            || !engine.getValue(group, "play")
            || engine.getValue(group, "loop_enabled")
            || engine.getValue(group, "slip_enabled")) {
        return;
    }

    PocketRaveSlipRoll.activeGroup = group;
    // Keep the native rolling-loop control pressed until the hand is removed.
    engine.setValue(group, "beatlooproll_0.5_activate", 1);
};
