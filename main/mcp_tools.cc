    // Online Music Player with Mic Auto-Mute while playing
    static auto& audio_svc = Application::GetInstance().GetAudioService();
    static NotifyPlayer music_player(audio_svc);
    static uint32_t music_playback_id = 1000;

    McpServer::GetInstance().AddTool(
        "self.music.play_url",
        "Play an online Ogg/Opus audio stream URL on the device speaker. "
        "Use this to play songs or bhajans after getting a stream URL.",
        PropertyList({Property("url", kPropertyTypeString),
                      Property("title", kPropertyTypeString)}),
        [](const PropertyList& properties) -> ReturnValue {
            auto url = properties["url"].value<std::string>();
            auto title = properties["title"].value<std::string>();
            music_player.Stop();
            // गाना शुरू होते ही माइक और वेक-वर्ड पूरी तरह बंद कर दें
            audio_svc.EnableVoiceProcessing(false);
            audio_svc.EnableWakeWordDetection(false);
            uint32_t id = ++music_playback_id;
            bool ok = music_player.Start(
                url, {}, id, nullptr,
                [](uint32_t, bool) {
                    // गाना पूरा खत्म होने पर माइक वापस चालू करें
                    audio_svc.EnableWakeWordDetection(true);
                });
            if (!ok) {
                audio_svc.EnableWakeWordDetection(true);
                return std::string("Failed to start music playback");
            }
            return std::string("Now playing: ") + title;
        });

    McpServer::GetInstance().AddTool(
        "self.music.stop",
        "Stop currently playing music on the device speaker.",
        PropertyList(),
        [](const PropertyList&) -> ReturnValue {
            music_player.Stop();
            audio_svc.EnableWakeWordDetection(true);
            return std::string("Music stopped");
        });
}
