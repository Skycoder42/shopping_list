import 'dart:convert';
import 'dart:io';

import 'package:source_helper/source_helper.dart';

import '../model/app_message_config.dart';

class WatchModelBuilder() {
  Future<void> build(AppMessageConfig config) async {
    await _updateMessageKeys(File(config.watchConfig), config.fieldKeys);
    await _buildModels(config);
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

  Future<void> _buildModels(AppMessageConfig config) async {
    final dataDir = Directory(config.watchOut);
    await dataDir.create(recursive: true);

    final modelsDir = await Directory.fromUri(dataDir.uri.resolve('models'))
        .create();

    for (final MapEntry(key: groupName, value: group)
        in config.targetGroups.entries) {
      final snakeName = groupName.snake;
      final groupFile = File.fromUri(modelsDir.uri.resolve('$snakeName.hpp'));
      final groupSink = groupFile.openWrite();
      try {
        groupSink
          ..writeln('#pragma once')
          ..writeln()
          ..writeln('#include <pebble.hpp>')
          ..writeln()
          ..write('namespace ')
          ..write(groupName.pascal)
          ..writeln(' {')
          ..writeln('namespace Watch {');

        _writeMessages(groupSink, group.watch);

        groupSink
          ..writeln('}')
          ..writeln()
          ..writeln('namespace App {');

        _writeMessages(groupSink, group.app);

        groupSink
          ..writeln('}')
          ..writeln('}');
      } finally {
        await groupSink.close();
      }
    }
  }

  void _writeMessages(StringSink sink, AppMessageGroup messages) {
    for (final MapEntry(key: messageName, value: message) in messages.entries) {
      sink
        ..write('class ')
        ..write(messageName.pascal)
        ..writeln(' final {')
        ..writeln('};')
        ..writeln();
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

class IndentedSink(final StringSink sink, final int indentation)
    implements StringSink {
  @override
  void write(Object? object) => sink.write(object);

  @override
  void writeAll(Iterable<dynamic> objects, [String separator = '']) =>
      sink.writeAll(objects, separator);

  @override
  void writeCharCode(int charCode) => sink.writeCharCode(charCode);

  @override
  void writeln([Object? object = '']) {
    sink.writeln(object);
    writeIndent();
  }

  void writeIndent() => sink.writeAll(List.filled(indentation, '  '));
}

extension on StringSink {
  IndentedSink get indent => switch (this) {
    IndentedSink(:final sink, :final indentation) => IndentedSink(
      sink,
      indentation + 1,
    ),
    final sink => IndentedSink(sink, 1),
  };
}
