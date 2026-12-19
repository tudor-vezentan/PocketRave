var PocketRaveProgressiveFreeze = {};
PocketRaveProgressiveFreeze.loop = null;
PocketRaveProgressiveFreeze.timer = 0;
PocketRaveProgressiveFreeze.defaultSize = 1 / 2;
PocketRaveProgressiveFreeze.minimumSize = 1 / 8;
PocketRaveProgressiveFreeze.allowedSizes = [
    0.125, 0.25, 0.5, 1, 2, 4, 8, 16, 32, 64, 128, 256, 512
];

PocketRaveProgressiveFreeze.init = function () {
    var group = "[Channel1]";
    if (!engine.getValue(group, "loop_enabled") && !engine.getValue(group, "slip_enabled")) {
        engine.setValue(group, "beatloop_size", PocketRaveProgressiveFreeze.defaultSize);
    }
};

PocketRaveProgressiveFreeze.ownsLoop = function (loop) {
    return loop !== null
        && engine.getValue(loop.group, "loop_enabled")
        && engine.getValue(loop.group, "loop_start_position") === loop.start
        && engine.getValue(loop.group, "loop_end_position") === loop.end;
};

PocketRaveProgressiveFreeze.release = function () {
    if (PocketRaveProgressiveFreeze.timer) {
        engine.stopTimer(PocketRaveProgressiveFreeze.timer);
        PocketRaveProgressiveFreeze.timer = 0;
    }

    var loop = PocketRaveProgressiveFreeze.loop;
    PocketRaveProgressiveFreeze.loop = null;
    if (loop === null) {
        return;
    }

    var unchanged = PocketRaveProgressiveFreeze.ownsLoop(loop)
        && engine.getValue(loop.group, "beatloop_size") === loop.size;

    if (loop.slip) {
        // Release the same native roll control even after resizing the loop.
        engine.setValue(loop.group, loop.activationControl, 0);
    } else if (PocketRaveProgressiveFreeze.ownsLoop(loop)) {
        engine.setValue(loop.group, "loop_enabled", 0);
    }

    if (unchanged && !engine.getValue(loop.group, "loop_enabled")
            && !engine.getValue(loop.group, "slip_enabled")) {
        // Keep the selected starting size available for the next gesture.
        engine.setValue(loop.group, "beatloop_size", loop.initialSize);
    }
};

PocketRaveProgressiveFreeze.shutdown = PocketRaveProgressiveFreeze.release;

PocketRaveProgressiveFreeze.scheduleNextStep = function () {
    var loop = PocketRaveProgressiveFreeze.loop;
    if (loop.size <= PocketRaveProgressiveFreeze.minimumSize) {
        return;
    }

    var bpm = engine.getValue(loop.group, "bpm");
    if (!isFinite(bpm) || bpm <= 0) {
        return;
    }

    // Let each loop play twice, with at least two beats between reductions.
    var interval = Math.round(60000 * Math.max(2, 2 * loop.size) / bpm);
    PocketRaveProgressiveFreeze.timer = engine.beginTimer(
        interval, PocketRaveProgressiveFreeze.advance, true);
};

PocketRaveProgressiveFreeze.advance = function () {
    PocketRaveProgressiveFreeze.timer = 0;
    var loop = PocketRaveProgressiveFreeze.loop;
    if (!PocketRaveProgressiveFreeze.ownsLoop(loop)) {
        return;
    }
    if (!engine.getValue(loop.group, "play")
            || Boolean(engine.getValue(loop.group, "slip_enabled")) !== loop.slip
            || engine.getValue(loop.group, "beatloop_size") !== loop.size) {
        return;
    }

    // Resize the existing loop without restarting Slip or moving its anchor.
    var nextSize = Math.max(PocketRaveProgressiveFreeze.minimumSize, loop.size / 2);
    engine.setValue(loop.group, "beatloop_size", nextSize);
    loop.start = engine.getValue(loop.group, "loop_start_position");
    loop.end = engine.getValue(loop.group, "loop_end_position");
    if (!engine.getValue(loop.group, "loop_enabled")
            || engine.getValue(loop.group, "beatloop_size") !== nextSize) {
        return;
    }

    loop.size = nextSize;
    PocketRaveProgressiveFreeze.scheduleNextStep();
};

PocketRaveProgressiveFreeze.handleGesture = function (value, group, slip) {
    if (value === 0) {
        PocketRaveProgressiveFreeze.release();
        return;
    }
    if (value !== 127 || PocketRaveProgressiveFreeze.loop !== null
            || !engine.getValue(group, "play")
            || engine.getValue(group, "loop_enabled")
            || engine.getValue(group, "slip_enabled")) {
        return;
    }

    var bpm = engine.getValue(group, "bpm");
    if (!isFinite(bpm) || bpm <= 0) {
        return;
    }

    // The Mixxx selector also offers smaller loops. Keep this IR effect
    // within the project's musical minimum, even if one of them is selected.
    var initialSize = Math.max(PocketRaveProgressiveFreeze.minimumSize,
        engine.getValue(group, "beatloop_size"));
    if (PocketRaveProgressiveFreeze.allowedSizes.indexOf(initialSize) === -1) {
        return;
    }

    var activationControl = (slip ? "beatlooproll_" : "beatloop_") + initialSize + "_activate";
    engine.setValue(group, activationControl, 1);
    if (!slip) {
        engine.setValue(group, activationControl, 0);
    }

    if (engine.getValue(group, "loop_enabled")) {
        PocketRaveProgressiveFreeze.loop = {
            group: group,
            start: engine.getValue(group, "loop_start_position"),
            end: engine.getValue(group, "loop_end_position"),
            initialSize: initialSize,
            size: initialSize,
            slip: slip,
            activationControl: activationControl
        };
        PocketRaveProgressiveFreeze.scheduleNextStep();
    } else if (slip) {
        engine.setValue(group, activationControl, 0);
    }
};

PocketRaveProgressiveFreeze.gesture = function (channel, control, value, status, group) {
    PocketRaveProgressiveFreeze.handleGesture(value, group, false);
};

PocketRaveProgressiveFreeze.slipGesture = function (channel, control, value, status, group) {
    PocketRaveProgressiveFreeze.handleGesture(value, group, true);
};
