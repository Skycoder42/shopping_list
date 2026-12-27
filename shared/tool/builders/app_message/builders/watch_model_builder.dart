import 'dart:collection';
import 'dart:convert';
import 'dart:io';

import '../model/app_message_config.dart';
import '../model/app_message_constants.dart';

class WatchModelBuilder() {
  Future<void> build(AppMessageConfig config) async {
    final keys = _collectKeys([config.watchMessages, config.appMessages]);
    await _updateMessageKeys(File(config.watchConfig), keys);
  }

  Set<String> _collectKeys(Iterable<AppMessageTarget> targets) {
    final allFields = SplayTreeSet<String>()
      ..addAll(
        targets
            .expand((t) => t.values)
            .expand((g) => g.values)
            .expand((m) => m.keys),
      );
    if (!allFields.add(AppMessageConstants.commandKey)) {
      throw const FormatException(
        'The field key "${AppMessageConstants.commandKey}" '
        'is reserved and must not be used',
      );
    }
    return allFields;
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
