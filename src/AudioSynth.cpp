#include "Entities/AudioSynth.h"

#include <math.h>
#include "Constants.h"

AudioSynth::AudioSynth(IAudioOutput* output) :
    _output(output){
    // 
}

void AudioSynth::playNote(const NoteInfo& note, AudioChannel channel){
    int voiceSlot = _findVoiceSlot(channel);
    if (voiceSlot == -1){
        return;
    }

    AudioVoice& voice = _voices[voiceSlot];
    voice.isActive = true;
    voice.gain = channel == AudioChannel::Main
        ? MAIN_TRACK_GAIN
        : BACKING_TRACK_GAIN;
    voice.phase = 0.0f;
    voice.phaseStep = _findPhaseStep(note.note);
    voice.channel = channel;
    voice.elapsedSamples = 0;
    voice.totalSamples = 
        (static_cast<uint32_t>(SAMPLE_RATE) * DEFAULT_NOTE_DURATION_MS) / 1000U;
}

// From HitEvaluator
void AudioSynth::onHitEvaluated(const EventHitEvaluated& evt){
    if (!evt.hasNote()){
        return;
    }

    if (evt.getHitRating() != HitRating::Miss){
        playNote(evt.getNote(), AudioChannel::Main);
    }
}

void AudioSynth::tick(){
    if (!_output){
        return;
    }

    for (size_t sampleId = 0; sampleId < SAMPLE_BUFFER_SIZE; sampleId++){
        float mix = 0.0f;

        for (size_t voiceId = 0; voiceId < MAX_VOICES; voiceId++){
            AudioVoice& voice = _voices[voiceId];
            if (!voice.isActive){
                continue;
            }

            float envelope = _createEnvelope(voice.elapsedSamples, voice.totalSamples);
            float wave = voice.channel == AudioChannel::Main
                ? _createSquare(voice.phase)
                : _createSquare(voice.phase);
            mix += wave * envelope * voice.gain;

            voice.phase += voice.phaseStep;
            if (voice.phase >= 1.0f){
                voice.phase -= floorf(voice.phase);
            }

            ++voice.elapsedSamples;
            if (voice.elapsedSamples >= voice.totalSamples){
                voice.isActive = false;
            }
        }

        if (mix > 1.0f){
            mix = 1.0f;
        } else if (mix < -1.0f){
            mix = -1.0f;
        }

        _soundBuffer[sampleId] = 
            static_cast<int16_t>(mix * MAX_POSITIVE_UINT16_VALUE);
    }

    _output->playSound(_soundBuffer, SAMPLE_BUFFER_SIZE);
}

float AudioSynth::_findPhaseStep(Note note){
    return _midiToHz(note) / SAMPLE_RATE;
}

int AudioSynth::_findVoiceSlot(AudioChannel channel){
    int backupId = -1;
    uint32_t maxElapsed = 0;
    for (int i = 0; i < MAX_VOICES; i++){
        if (!_voices[i].isActive){
            return i;
        }
        
        if (channel == AudioChannel::Backing
            && _voices[i].channel == AudioChannel::Main){
            continue;
        }
        
        float currentElapsed = _voices[i].elapsedSamples;
        if (currentElapsed > maxElapsed){
            backupId = i;
            maxElapsed = currentElapsed;
        }
    }

    return backupId;
}

float AudioSynth::_createEnvelope(uint32_t elapsedSamples, uint32_t totalSamples){
    if (totalSamples == 0 || elapsedSamples >= totalSamples) {
        return 0.0f;
    }

    uint32_t attackSamples = 
        (static_cast<uint32_t>(SAMPLE_RATE) * DEFAULT_ATTACK) / 1000U;
    uint32_t releaseSamples = 
        (static_cast<uint32_t>(SAMPLE_RATE) * DEFAULT_RELEASE) / 1000U;

    if (attackSamples + releaseSamples > totalSamples) {
        attackSamples = totalSamples / 2U;
        releaseSamples = totalSamples - attackSamples;
    }

    if (attackSamples > 0 && elapsedSamples < attackSamples) {
        return static_cast<float>(elapsedSamples) / static_cast<float>(attackSamples);
    }

    uint32_t releaseStart = totalSamples - releaseSamples;
    if (releaseSamples > 0 && elapsedSamples >= releaseStart) {
        uint32_t remaining = totalSamples - elapsedSamples;
        return static_cast<float>(remaining) / static_cast<float>(releaseSamples);
    }

    return 1.0f;
}

float AudioSynth::_midiToHz(Note note){
    return NOTE_A_HZ * powf(
        2.0f, 
        (static_cast<float>(note) - static_cast<float>(Note::NA4)) 
        / static_cast<float>(NB_SEMITONES));
}

// Not currently used but a synth would'nt be one without it
float AudioSynth::_createSin(float phase) {
    return sinf(phase * 2.0f * PI);
}

float AudioSynth::_createSquare(float phase) {
    return (phase < 0.5f) 
        ? 1.0f 
        : -1.0f;
}

// Not currently used but a synth would'nt be one without it
float AudioSynth::_createTriangle(float phase) {
    if (phase < 0.25f) {
        return TRIANGLE_WAVE_SLOPE * phase;
    }
    if (phase < 0.75f) {
        return 
            TRIANGLE_WAVE_PEAK_OFFSET - (TRIANGLE_WAVE_SLOPE * phase);
    }
    return 
        (TRIANGLE_WAVE_SLOPE * phase) - TRIANGLE_WAVE_SLOPE;
}