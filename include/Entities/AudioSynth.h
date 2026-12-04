#pragma once

#include "Interfaces/IObserver.h"
#include "Interfaces/IAudioOutput.h"
#include "Enums/AudioChannel.h"
#include "Enums/Note.h"
#include "Entities/NoteInfo.h"
#include "Entities/AudioVoice.h"
#include "Events/EventHitEvaluated.h"
#include "Configs/AudioConfig.h"

class AudioSynth : public IObserver<EventHitEvaluated>{
    public:
        AudioSynth(IAudioOutput* output);
        void playNote(const NoteInfo& note, AudioChannel audioChannel);
        void tick();
        void onHitEvaluated(const EventHitEvaluated& evt);

    private:
        IAudioOutput* _output;
        AudioVoice _voices[MAX_VOICES]{};
        int16_t _soundBuffer[SAMPLE_BUFFER_SIZE]{};

        void onNotify(const EventHitEvaluated& evt) override {
            onHitEvaluated(evt);
        }

        float _createEnvelope(uint32_t elapsedSamples, uint32_t totalSamples);
        float _findPhaseStep(Note note);
        int _findVoiceSlot(AudioChannel channel);
        float _midiToHz(Note note);
        float _createSin(float phase);
        float _createSquare(float phase);
        float _createTriangle(float phase);
};