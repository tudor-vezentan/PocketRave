# TTP229 HW-136 bench test

The photographed module uses the TTP229 two-wire clock/data protocol. The datasheet specifies 2.4–5.5 V operation, default eight-key and single-key modes, and an active-low serial interface. See the [manufacturer product table](https://www.tontek.com.tw/product/product2?idx=97&lang=en) and [datasheet](https://makerhero.com/img/files/download/TTP229-Datasheet.pdf).

Disconnect USB and previous modules. Wire VCC to Uno 5 V, GND to GND, SCL to D4 and SDO to D2. Leave OUT1–OUT8 unused. Initially leave P1/P2 open and confirm keys 1–8 after power-on calibration. Use Serial Monitor at 115200 baud.

For 16-key multikey mode, power off and bridge the following hole pairs on the photographed board using secure removable links if available. P1 is the right block and P2 the left block when facing the board as in the owner's photograph (header on the left, pad 1 at the lower end). Each link joins two holes within one block, across the same row. The option numbering is P1 1–4 (TP0–TP3) and P2 5–8 (TP4–TP7), as documented in the [module option manual](https://smartxpwiki.ewi.utwente.nl/lib/exe/fetch.php?media=ttp229_manual_2.pdf) and [board reference](https://okiraku-camera.tokyo/blog/?p=6148).

| Link | Row from top | Function |
|---|---|---|
| P1, position 3 (TP2) | Second | Enable 16 keys |
| P1, position 4 (TP3) | First | Multikey option |
| P2, position 5 (TP4) | First | Multikey option |

Leave other option holes open. Repower, wait without touching the pads, and send `6` in Serial Monitor to select 16-bit reads. `8` returns the reader to eight-bit reads; the physical module mode depends on its power-on links. If removable contacts cannot be secured, complete the default eight-key check first and defer full-mode testing until suitable links are available.

Test each enabled key individually, hold several simultaneously and release them independently. Repeat using a dry thin nonconductive plastic sheet laid flat over the pad surface. Avoid metal or metallized film. Place the sheet before powering the module or allow recalibration with all keys released. Test fast taps and hold/release; record missed touches, extra detections, and noticeable latency. Send `s` to measure mean serial frame-read duration. The sketch polls every 10 ms and requires two matching frames; this measures host-side timing, not physical touch-to-detection latency. Measure end-to-end delay separately if needed.

Example output (illustrative):

```text
Reader mode: 16
2100 ms | Active: 1
2250 ms | Active: 1 5 16
2410 ms | Active: 5 16
2650 ms | Active: none
```

## Physical results

- The owner confirmed successful touch detection in the default eight-key mode, including fast taps. Simultaneous touches produced only one active key, consistent with the default single-key configuration.
- Detection also worked through a thin plastic sheet and a plastic set square approximately 1 mm thick. The original packaging film triggered the sensor itself, so it is unsuitable as a test overlay.
- During the first sixteen-key multikey trial with improvised wire links, the owner reported phantom activation of key 3. The recording also showed repeated key 3 states between other key events and occasional large changes in the active set. Recheck using only the TP2 link, a fresh untouched power-up, and secure short links before accepting multikey operation.
- After removing the two multikey links and leaving only the TP2 link installed, the owner confirmed that all sixteen keys responded individually with no false detections.
- Adding the P1 TP3 link caused incorrect key reports. With TP2 and P2 TP4 linked and TP3 open, the owner again confirmed correct individual detection across all sixteen keys and verified that each of the two groups (keys 1–4/9–12 and 5–8/13–16) accepts one simultaneous touch independently. After a later power cycle, phantom key 3 returned. Recheck power-up calibration and temporary link stability before proceeding with full multikey mode.
- After repositioning the temporary links away from pad traces, the owner installed all three option links and confirmed accurate individual and simultaneous detection of all sixteen pads, including through approximately 1 mm of plastic. No anomalous readings were reported. The closely spaced pads can receive unintended adjacent touches; evaluate a printed overlay or physical separation during final enclosure design.
- The functional keypad test passed. Response to quick taps was satisfactory to the owner; quantitative frame timing and end-to-end latency remain to be measured during combined hardware testing.
