"""All sizes of alpha_nemri in mm. X forward, Y left, Z up. Z = 0 is the hip axis height.
Leg and hip distances are the ones of version 2, so the walking code did not change. The shape is soft and round, for children.
Change a value here, then run build.py again."""
# ---- MG90S-size motor. TYPICAL values, not measured on yours: print fit_tester.stl first
SV_L, SV_W = 22.8, 12.2       # body
SV_END = 6.0                  # shaft centre to the near end of the body
SV_BASE = 16.5                # bottom of the body to the underside of the ears
EAR_L, EAR_T = 32.4, 2.5      # over the ears
EAR_HOLES = 27.6              # between the ear screw holes
SV_TOP = 6.2                  # underside of ears to top of body
SV_BOSS, BOSS_D = 10.0, 11.8  # underside of ears to top of the round gearbox part
SV_SPLINE = 13.2              # underside of ears to shaft tip
HORN_LO, HORN_HI = 12.6, 14.4 # underside of ears to the horn's arm (under side, top side)
HUB_D, HUB_LO = 7.2, 10.4     # horn hub
HORN2_L, HORN1_L = 16.5, 18.0 # hub centre to arm tip: two-arm horn, one-arm horn
HORN_W0, HORN_W1 = 6.4, 4.4   # arm width at the hub and at the tip
GAP = .25                     # print clearance per side
EAR_SCREW, HORN_SCREW, M3_TAP, M3_FREE = 1.6, 1.0, 2.6, 3.4   # hole diameters
SWITCH_W, SWITCH_H = 13.6, 8.8                                # hole for the KCD11 rocker switch: typical, measure yours
PLUG_Y, PLUG_W, PLUG_H = 13.0, 7.0, 11.0                      # hole for the 3-pin charging plug (JST-XH): typical, measure yours
# ---- legs
HIP_X = 52.5                  # hip axes at +- this
THIGH, SHIN = 46.0, 48.0      # must match firmware/alpha_nemri/gait.h
EAR_Y = 42.0                  # underside of the ears of every leg motor, all point outwards
THIGH_IN = EAR_Y + HORN_LO - 1.4; THIGH_T = 7.4; THIGH_OUT = THIGH_IN + THIGH_T
THIGH_R = 12.0
SHIN_IN, SHIN_OUT = 35.5, 47.0   # the lower leg's plate, from inside to outside
FOOT_R, FOOT_W, FOOT_YC = 9.0, 16.0, 41.5   # ball foot: radius, width, middle
BAND_W, BAND_T = 5.0, 1.0        # groove for a strip of rubber
# ---- body
HALF_W, WALL = 24.0, 2.4      # the frame between the legs
SKIN = 1.6                    # back cover and head
Z_BOT, Z_RIM = -15.5, 9.0     # frame: underside, top edge
EDGE = 5.0                    # rounding of the frame's lower edge
X_FRONT, X_BACK = 66.5, -63.0
BACK_X = -8.0                 # middle of the round back cover
DOME_X, DOME_Y, DOME_R, DOME_Z = 32.0, 18.0, 20.0, 17.0     # its four corner balls
DOME_TOP = 30.0               # size of the soft hill in the middle
TAB_X = (-20.5, 20.5)         # the cover's screw tabs
DECK_T = 1.8
RIB_X = (-34.0, 0.0)          # the cover's ribs that press on the deck
# ---- neck and head
NECK_X, NECK_EAR = 58.0, 19.0                 # neck motor shaft, underside of its ears
COLLAR_TOP = 26.0
HEAD_X, HEAD_R, HEAD_S, HEAD_C, CAP_Z = 60.0, 24.5, .96, 47.5, 58.0     # ball head: middle, radius, flattening, height of its middle, joint with the cap
