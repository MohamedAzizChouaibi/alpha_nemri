// Words the robot understands, without internet. Add your own: {"words in English", "command"}.
// Commands are the same as in the Serial Monitor. Keep phrases of 2 words or more: single words give false alarms.
#pragma once
struct Phrase { const char *say, *command; };
const Phrase PHRASES[] = {
  {"wake up", "wake"}, {"stand up", "stand"}, {"sit down", "sit"}, {"lie down", "rest"}, {"take a rest", "rest"}, {"go to sleep", "sleep"},
  {"walk forward", "go 1 0"}, {"walk back", "go -1 0"}, {"turn left", "go 0 1"}, {"turn right", "go 0 -1"}, {"trot forward", "trot 1 0"}, {"trot back", "trot -1 0"}, {"trot left", "trot 0 1"}, {"trot right", "trot 0 -1"},
  {"stop moving", "stop"}, {"say hello", "hi"}, {"shake hands", "shake"}, {"do some push ups", "pushup"}, {"stretch your legs", "stretch"}, {"tail up", "buttup"}, {"look around", "look"},
  {"start dancing", "dance"}, {"kick the ball", "kick"}, {"nod your head", "nod"}, {"start boxing", "box"}, {"sniff the floor", "sniff"}, {"play alone", "alone"}, {"be quiet", "mute"}, {"play sound", "sound"},
};
const int N_PHRASES = sizeof(PHRASES) / sizeof(PHRASES[0]);
