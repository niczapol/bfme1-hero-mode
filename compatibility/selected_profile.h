#pragma once
struct Payload {
    const wchar_t *name;
    const char *sha;
};
static const Payload payload[] = {
    {L"hero-mode.dll", "db29a97ccda7ba3d1acb44acbaace74c917022e4b91abfb1fae9153c06a8edd6"},
    {L"hero-mode.ini", "82117e06e9a7baa10c0d174292afcc11b532d2abf7099d55624e5c264dfd33c2"},
};
static const char *game_sha = "bd2e2071afa49153e69de64c3f6f4ed9ae1cdb58cd7aa6a7bb89a98747eff694";
static const char *catalog_sha = "fb002c634b60643019dc0ba32ff156494829189266157b319b08fc0924f05a91";
static const char *root_archives[] = {
    "AmbientStreams.big",
    "Audio.big",
    "Bases.big",
    "Data.big",
    "English.big",
    "INI.big",
    "Libraries.big",
    "Maps.big",
    "Music.big",
    "Russian.big",
    "RussianAudio.big",
    "Shaders.big",
    "Terrain.big",
    "Textures.big",
    "W3D.big",
    "Window.big",
    "_englishpatch101.big",
    "_englishpatch102.big",
    "_englishpatch103.big",
    "_patch101.big",
    "_patch102.big",
    "_patch103.big",
    "_russianpatch103.big",
    "lotrsec.big",
};
struct Donor {
    const char *resource;
};
static const Donor donors[] = {
    {"art\\textures\\g_arrow.dds"},     {"art\\textures\\ruelrond2_h.dds"},
    {"art\\textures\\ruelrond2_m.dds"}, {"art\\textures\\rulaelvnwrriorl.dds"},
    {"art\\textures\\w_arrow.dds"},     {"art\\w3d\\guaragorn_skl.w3d"},
    {"art\\w3d\\gufaramir_skl.w3d"},    {"art\\w3d\\gugandalfg_skl.w3d"},
    {"art\\w3d\\gugdfhrs_skl.w3d"},     {"art\\w3d\\iusaruman_skl.w3d"},
    {"art\\w3d\\rugimli_skl.w3d"},      {"art\\w3d\\rutheoden_skl.w3d"},
    {"art\\w3d\\rueomer_skl.w3d"},      {"art\\w3d\\ruewnhrhrs_skl.w3d"},
    {"art\\w3d\\ruhhs_theo_skl.w3d"},   {"art\\w3d\\rufrodo_skl.w3d"},
    {"art\\w3d\\rusam_skl.w3d"},
};
struct DonorVersion {
    const char *resource;
    const char *archive;
    unsigned long long bytes;
    const char *sha;
};
static const DonorVersion donor_versions[] = {
    {"art\\textures\\g_arrow.dds", "Textures.big", 5616,
     "a67747e1a38c2d0af6cb290aee34aaa446d5b14b2df454ab6d10e2b593e375de"},
    {"art\\textures\\ruelrond2_h.dds", "Textures.big", 87536,
     "815afcd8cb4e6b72c53202fefb2be23f46fca0d4dc15f03987e99b421ac5d9ac"},
    {"art\\textures\\ruelrond2_m.dds", "Textures.big", 22000,
     "a0f1e0d75c101ca9798faf4bea5e56d34d64e4057aae252db4a404e2e7f43ce6"},
    {"art\\textures\\rulaelvnwrriorl.dds", "Textures.big", 5616,
     "882b90373fb893e174a6de13835cfbadee9e68ff2141ca0e7d2b9e8d0ded87df"},
    {"art\\textures\\w_arrow.dds", "Textures.big", 5616,
     "5e6324b8817a2b141716d5a1c2e4723e78f949d84d903d29fc7f2cf72cb8ef69"},
    {"art\\w3d\\guaragorn_skl.w3d", "W3D.big", 3308,
     "0f49a5c0669a4ea03a466bdfd5bbe4013980349f4a575b928155a77bf599e230"},
    {"art\\w3d\\gufaramir_skl.w3d", "W3D.big", 3200,
     "a2189a4f36efdf0ce81112af7a036d9bb6e6558eb879c93be83904bf815d2139"},
    {"art\\w3d\\gugandalfg_skl.w3d", "W3D.big", 4172,
     "69ce758eb7a117a6318d2afdd67113d8adf5b75b667b05b670882be539ae6691"},
    {"art\\w3d\\gugdfhrs_skl.w3d", "W3D.big", 5252,
     "0380bed96a5980600f61432bc59eda2cf972f94b26eab1ca272fa2b7685d44ed"},
    {"art\\w3d\\iusaruman_skl.w3d", "W3D.big", 3956,
     "c843db6175ec8495f4d51533c9000c76888b772ad627677054986ba56f99dd4d"},
    {"art\\w3d\\rugimli_skl.w3d", "W3D.big", 4172,
     "bd3403faa37cc8bdc8c38af4dfdd7830c22dfda5fce11ed50354a56db2642c1b"},
    {"art\\w3d\\rutheoden_skl.w3d", "W3D.big", 2768,
     "636d8f9bf44c909773f095e09abd0439f284d1652b59984ba751f8e55794eeda"},
    {"art\\w3d\\rueomer_skl.w3d", "W3D.big", 2228,
     "a722966f1f9a713b7bf23f1311e38096bfbe45a87e4ec2ba468a458c49d37b16"},
    {"art\\w3d\\ruewnhrhrs_skl.w3d", "W3D.big", 6548,
     "8ac5e7849fcc222eaf301490626746910a1d71f9314ad7bcac0a130b2140de6c"},
    {"art\\w3d\\ruhhs_theo_skl.w3d", "W3D.big", 5900,
     "a582e6bb9a7a05a3500da2e0b82f5d94c715fbcfb32f27d60c8f22400fcce404"},
    {"art\\w3d\\rufrodo_skl.w3d", "W3D.big", 2444,
     "36338e066697e1ff819c2c3944a9681a14356dff93cc179dcd3ae944602c01ac"},
    {"art\\w3d\\rusam_skl.w3d", "W3D.big", 2660,
     "cbc4ca82cd6e33e96714305364897fe6cf3bb5c6881f8bafe24955a79c311c8a"},
};
