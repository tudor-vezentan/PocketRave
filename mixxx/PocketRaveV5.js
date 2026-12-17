var PocketRave = {};
PocketRave.timer = 0;
PocketRave.active = false;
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
PocketRave.shutdown = PocketRave.stop;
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