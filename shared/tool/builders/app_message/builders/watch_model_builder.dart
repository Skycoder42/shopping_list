import 'dart:convert';
import 'dart:io';

import '../model/app_message_config.dart';
import 'header_writer.dart';
import 'source_writer.dart';

class WatchModelBuilder() {
  final headerWriter = HeaderWriter();
  final sourceWriter = SourceWriter();

  Future<void> build(AppMessageConfig config) async {
    await _updateMessageKeys(File(config.watchConfig), config.fieldKeys);

    final dataDir = Directory(config.watchOut);
    await dataDir.create(recursive: true);
    await _buildModels(dataDir, config);
  }

  Future<void> _updateMessageKeys(File packageFile, Set<String> keys) async {
    final originalJson = await packageFile.readAsString();
    final packageData = json.decode(originalJson) as Map<String, dynamic>;

    (packageData
          .getOrAdd('pebble', <String, dynamic>{})
          .getOrAdd('messageKeys', <dynamic>[]))
      ..clear()
      ..addAll(keys);

    final updatedJson = const JsonEncoder.withIndent('  ').convert(packageData);
    await packageFile.writeAsString('$updatedJson\n');
  }

  Future<void> _buildModels(Directory dataDir, AppMessageConfig config) async {
    final modelsDir = await Directory.fromUri(dataDir.uri.resolve('models'))
        .create();

    for (final MapEntry(key: modelName, value: model)
        in config.models.entries) {
      await headerWriter.writeHeader(modelsDir, modelName, model);
      await sourceWriter.writeSource(modelsDir, modelName, model);
    }
  }
}

extension on Map<String, dynamic> {
  T getOrAdd<T>(String key, T defaultValue) => switch (this[key]) {
    final T value => value,
    null => this[key] = defaultValue,
    final other => throw FormatException(
      'Unexpected value for key $key: $other',
      this,
    ),
  };
}
