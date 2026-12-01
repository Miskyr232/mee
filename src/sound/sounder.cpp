#include "mee/engine-resources/engine-resources.hpp"
#include <mee/sound/sounder.hpp>

void Sounder::play(SoundID id, float volume, float pitch, float pan){
    cmds.push_back(
        {
            id,
            volume,
            pitch,
            pan
        }
    );
}

void Sounder::flush(EngineResources& res){
    for(auto& cmd : cmds){
        const Sound& sound = res.soundManager.getSound(cmd.id);

        SetSoundVolume(sound, cmd.volume);
        SetSoundPitch(sound, cmd.pitch);
        SetSoundPan(sound, cmd.pan);

        PlaySound(sound);
    }
    cmds.clear();
}
