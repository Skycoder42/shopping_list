import 'dart:convert';
import 'dart:io';

import 'package:source_helper/source_helper.dart';

import '../../model/app_message_config.dart';
import '../../util/formatting_sink.dart';
import 'model_header_writer.dart';
import 'model_source_writer.dart';

class WatchModelBuilder() {
  final headerWriter = ModelHeaderWriter();
  final sourceWriter = ModelSourceWriter();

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

    await _buildMaxPayloadSizes(modelsDir, config);

    for (final MapEntry(key: modelName, value: model)
        in config.models.entries) {
      await _buildStruct(modelsDir, modelName, model, vector: true);
    }

    await _buildMessages(modelsDir, config);
  }

  Future<void> _buildMaxPayloadSizes(
    Directory dataDir,
    AppMessageConfig config,
  ) async {
    final (app: inboxSize, watch: outboxSize) = config.maxPayloadSizes();

    final metaHeaderFile = File.fromUri(dataDir.uri.resolve('constants.h'));
    final metaHeaderSink = await metaHeaderFile.openWriteFormatted();
    try {
      metaHeaderSink
        ..writeln('#pragma once')
        ..writeln()
        ..writeln('#include <stdint.h>')
        ..writeln()
        ..writeln('const uint32_t appMessageMaxInboxSize = $inboxSize;')
        ..writeln('const uint32_t appMessageMaxOutboxSize = $outboxSize;');
    } finally {
      await metaHeaderSink.flush();
      await metaHeaderSink.close();
    }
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
