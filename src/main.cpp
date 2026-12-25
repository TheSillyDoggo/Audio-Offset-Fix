#include <Geode/Geode.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/loader/SettingV3.hpp>

using namespace geode::prelude;

asp::Instant g_lastMix;
asp::Instant g_maybeNextMix;
bool g_enabled;
bool g_onlyOnStart;
bool g_staticOffset;
bool g_isStart;

double getMixTime()
{
    static FMOD::System* system = FMODAudioEngine::get()->m_system;

    unsigned int bufferLength = 512;
    int numBuffers = 4;
    int sampleRate = 44100;
    system->getDSPBufferSize(&bufferLength, &numBuffers);
    system->getSoftwareFormat(&sampleRate, nullptr, nullptr);

    double secondsRemaining = (double)bufferLength / (double)sampleRate;
    return secondsRemaining;
}

FMOD_RESULT F_CALLBACK onPostMixCallback(FMOD_SYSTEM* system, FMOD_SYSTEM_CALLBACK_TYPE type, void* cmdData1, void* cmdData2, void* userData)
{
    g_lastMix = asp::Instant::now();
    g_maybeNextMix = g_lastMix + asp::Duration::fromMicros(getMixTime() * 1000000LL);
    
    return FMOD_OK;
}

$on_mod(Loaded)
{
    FMODAudioEngine::get()->m_system->setCallback(&onPostMixCallback, FMOD_SYSTEM_CALLBACK_PREMIX);
    g_enabled = Mod::get()->getSettingValue<bool>("enabled");
    g_onlyOnStart = Mod::get()->getSettingValue<bool>("only-on-start");
    g_staticOffset = Mod::get()->getSettingValue<bool>("static-offset");

    listenForSettingChanges<bool>("enabled", [](bool value) { g_enabled = value; });
    listenForSettingChanges<bool>("only-on-start", [](bool value) { g_onlyOnStart = value; });
    listenForSettingChanges<bool>("static-offset", [](bool value) { g_staticOffset = value; });
};

class $modify (PlayLayer)
{
    void prepareMusic(bool dontWait)
    {
        g_isStart = true;
        PlayLayer::prepareMusic(dontWait);
        g_isStart = false;
    }
};

class $modify (FMODAudioEngine)
{
    void setMusicTimeMS(unsigned int time, bool dontWait, int musicID)
    {
        if (g_enabled && (g_onlyOnStart ? g_isStart : true))
        {
            if (g_staticOffset)
            {
                time += g_lastMix.absDiff(g_maybeNextMix).millis();
            }
            else
            {
                auto now = asp::Instant::now();
                if (g_maybeNextMix > now)
                    time += now.absDiff(g_maybeNextMix).millis();
            }
        }
        
        FMODAudioEngine::setMusicTimeMS(time, dontWait, musicID);
    }
};