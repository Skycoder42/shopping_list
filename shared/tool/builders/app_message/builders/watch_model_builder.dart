import 'dart:convert';
import 'dart:io';

import 'package:source_helper/source_helper.dart';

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
      await _buildStruct(modelsDir, modelName, model, vector: true);
    }

    await _buildMessages(modelsDir, config);
  }

  Future<void> _buildMessages(
    Directory modelsDir,
    AppMessageConfig config,
  ) async {
    final messagesDir = await Directory.fromUri(
      modelsDir.uri.resolve('messages'),
    ).create();

    for (final MapEntry(key: groupName, value: group)
        in config.targetGroups.entries) {
      final groupDir = await Directory.fromUri(
        messagesDir.uri.resolve(groupName.snake),
      ).create();

      for (final MapEntry(key: messageName, value: message)
          in group.all.entries) {
        await _buildStruct(
          groupDir,
          '${groupName.pascal}${messageName.pascal}',
          message,
        );
      }
    }
  }

  Future<void> _buildStruct(
    Directory targetDir,
    String name,
    AppMessage message, {
    bool vector = false,
  }) async {
    final fullName = name.pascal;
    await headerWriter.writeHeader(
      targetDir,
      fullName,
      message,
      vector: vector,
    );
    await sourceWriter.writeSource(
      targetDir,
      fullName,
      message,
      vector: vector,
    );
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
