TEST_CASE ("Boot performance")
{
    BENCHMARK_ADVANCED ("Processor constructor")
    (Catch::Benchmark::Chronometer chronometer)
    {
        std::vector<Catch::Benchmark::storage_for<PluginProcessor>> storage (size_t (chronometer.runs()));
        chronometer.measure ([&] (int i) { storage[(size_t) i].construct(); });
    };

    // BENCHMARK_ADVANCED ("Processor destructor")
    // (Catch::Benchmark::Chronometer chronometer)
    // {
    //     auto gui = juce::ScopedJuceInitialiser_GUI {};
    //     std::vector<Catch::Benchmark::destructable_object<PluginProcessor>> storage (size_t (chronometer.runs()));
    //     for (auto& s : storage)
    //         s.construct();
    //     chronometer.measure ([&] (int i) { storage[(size_t) i].destruct(); });
    // };

    BENCHMARK_ADVANCED ("Editor open and close")
    (Catch::Benchmark::Chronometer chronometer)
    {
        PluginProcessor plugin;

        // due to complex construction logic of the editor, let's measure open/close together
        chronometer.measure ([&] (int /* i */) {
            auto editor = plugin.createEditorAndMakeActive();
            plugin.editorBeingDeleted (editor);
            delete editor;
            return plugin.getActiveEditor();
        });
    };
}
