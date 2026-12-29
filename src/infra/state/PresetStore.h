#pragma once

#include <memory>
#include <string>
#include <vector>

/**
  PresetStore (SQLite)
  --------------------
  A minimal wrapper that stores and retrieves APVTS preset blobs in SQLite.

  Usage:
  - open(dbPath)
  - savePreset(name, blob)
  - loadPreset(name, outBlob)
*/
class PresetStore
{
public:
  PresetStore();
  ~PresetStore();
  PresetStore(const PresetStore&) = delete;
  PresetStore& operator=(const PresetStore&) = delete;
  PresetStore(PresetStore&&) noexcept;
  PresetStore& operator=(PresetStore&&) noexcept;

  bool open(const std::string& filePath);
  void close();

  bool savePreset(const std::string& name, const std::string& blob);
  bool loadPreset(const std::string& name, std::string& outBlob);
  bool deletePreset(const std::string& name);
  std::vector<std::string> listPresets() const;

  const std::string& lastError() const { return lastErr; }

private:
  struct Impl;
  std::unique_ptr<Impl> impl;
  std::string lastErr;
};
