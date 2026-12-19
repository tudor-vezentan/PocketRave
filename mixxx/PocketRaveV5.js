var PocketRave = {};
PocketRave.timer = 0;
PocketRave.active = false;
PocketRave.freezeLoop = null;
PocketRave.init = function () {};
PocketRave.stop = function () {
    if (PocketRave.timer) {
        engine.stopTimer(PocketRave.timer);
        PocketRave.timer = 0;
    }
    if (PocketRave.active) {
        engine.scratchDisable(1);
        PocketRave.active = false;
    }
};
PocketRave.shutdown = function () {
    PocketRave.releaseDropFreeze();
    PocketRave.stop();
};
PocketRave.rotate = function (channel, control, value, status, group) {
    if (value !== 1 && value !== 127) return;
    if (!PocketRave.active) {
        engine.scratchEnable(1, 24, 33.333333, 0.125, 0.00390625);
        PocketRave.active = true;
    }
    engine.scratchTick(1, value === 1 ? 1 : -1);
    if (PocketRave.timer) engine.stopTimer(PocketRave.timer);
    PocketRave.timer = engine.beginTimer(180, function () {
        PocketRave.timer = 0;
        PocketRave.stop();
    }, true);
};

PocketRave.releaseDropFreeze = function () {
    var loop = PocketRave.freezeLoop;
    PocketRave.freezeLoop = null;
    if (loop
            && engine.getValue(loop.group, "loop_enabled")
            && engine.getValue(loop.group, "loop_start_position") === loop.start
            && engine.getValue(loop.group, "loop_end_position") === loop.end) {
        engine.setValue(loop.group, "loop_enabled", 0);
    }
};

PocketRave.dropFreeze = function (channel, control, value, status, group) {
    if (value === 0) {
        PocketRave.releaseDropFreeze();
        return;
    }
    if (value !== 127 || PocketRave.freezeLoop
            || !engine.getValue(group, "play")
            || engine.getValue(group, "loop_enabled")
            || engine.getValue(group, "slip_enabled")) {
        return;
    }

    engine.setValue(group, "beatloop_0.5_activate", 1);
    engine.setValue(group, "beatloop_0.5_activate", 0);
    if (engine.getValue(group, "loop_enabled")) {
        PocketRave.freezeLoop = {
            group: group,
            start: engine.getValue(group, "loop_start_position"),
            end: engine.getValue(group, "loop_end_position")
        };
    }
};
