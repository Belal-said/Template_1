# Wiring Reference — Motorized Standing Desk

Matches pin assignments in `arduino/desk_control.ino`.

## Power

- 12 V 10 A PSU **+** → common 12 V rail → BTS7960 #1 `B+` and BTS7960 #2 `B+`
- 12 V PSU **−** → common ground rail → BTS7960 #1 `B-`, BTS7960 #2 `B-`,
  and Arduino Nano `GND`
- A small 12 V→5 V buck converter feeds the Arduino Nano's `5V` pin from the
  same 12 V rail (don't power the Nano over USB in the finished desk — one
  supply, one ground reference, fewer failure points)

## Logic (Arduino Nano)

| Nano pin | Signal | Goes to |
|---|---|---|
| D2 | UP button | button leg (other leg → GND), `INPUT_PULLUP` |
| D3 | DOWN button | button leg (other leg → GND), `INPUT_PULLUP` |
| D5 | RPWM1 | BTS7960 #1 `RPWM` |
| D6 | LPWM1 | BTS7960 #1 `LPWM` |
| D7 | EN1 | BTS7960 #1 `R_EN` + `L_EN` tied together |
| D9 | RPWM2 | BTS7960 #2 `RPWM` |
| D10 | LPWM2 | BTS7960 #2 `LPWM` |
| D8 | EN2 | BTS7960 #2 `R_EN` + `L_EN` tied together |
| A0 | IS1 (optional) | BTS7960 #1 `R_IS`/`L_IS` tied together |
| A1 | IS2 (optional) | BTS7960 #2 `R_IS`/`L_IS` tied together |
| D13 | status LED | LED → 220Ω resistor → GND |
| 5V / GND | logic power | BTS7960 #1 and #2 `VCC` / `GND` |

Current-sense (IS) wiring is only needed if you enable
`ENABLE_CURRENT_SENSE` in the sketch. Leave A0/A1 disconnected otherwise.

## Motor side

- BTS7960 #1 `M+` / `M-` → Actuator 1's two motor leads
- BTS7960 #2 `M+` / `M-` → Actuator 2's two motor leads

The actuators' built-in limit switches are wired internally in series with
their motor leads — no separate wiring needed for them; they simply cut the
actuator's own circuit at each end of travel.

## Safety notes

- `R_EN`/`L_EN` are driven low (disabled) by the firmware at boot, on fault,
  and whenever idle — never left floating or tied permanently high.
- Never press UP and DOWN at once expecting anything but stop — the firmware
  treats that as no motion requested.
- Ground the PSU chassis / metal frame per local wiring practice if the PSU
  case is conductive and desk metalwork is exposed.
