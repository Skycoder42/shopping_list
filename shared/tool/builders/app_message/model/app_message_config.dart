import 'dart:collection';
import 'dart:math';

import 'package:freezed_annotation/freezed_annotation.dart';

import '../../yaml_serializable.dart';
import 'app_message_constants.dart';
import 'app_message_field.dart';

part 'app_message_config.freezed.dart';
part 'app_message_config.g.dart';

@freezed
sealed class const AppMessageConfig._() with _$AppMessageConfig {
  static final _fieldKeys = Expando<Set<String>>('AppMessageConfig.fieldKeys');
  static final _targetGroups = Expando<AppMessageTargetGroups>(
    'AppMessageConfig.targetGroups',
  );

  @yamlSerializable
  const factory({
    required String watchOut,
    required String watchConfig,
    @Default(256) int maxStringSize,
    @Default({}) AppMessageGroup models,
    @Default({}) AppMessageTarget watchMessages,
    @Default({}) AppMessageTarget appMessages,
  }) = _AppMessageConfig;

  factory fromYaml(Map<dynamic, dynamic>? json) =>
      _$AppMessageConfigFromJson(json!);

  Set<String> get fieldKeys =>
      _fieldKeys[this] ??= _collectKeys([watchMessages, appMessages]);

  AppMessageTargetGroups get targetGroups =>
      _targetGroups[this] ??= _collectTargetGroups();

  ({int watch, int app}) maxPayloadSizes() {
    final modelSizes = <String, int>{};
    // Precompute model sizes
    models._maxPayloadSize(maxStringSize, modelSizes, addModel: true);
    return (
      watch: watchMessages._maxPayloadSize(maxStringSize, modelSizes),
      app: appMessages._maxPayloadSize(maxStringSize, modelSizes),
    );
  }

  Set<String> _collectKeys(Iterable<AppMessageTarget> targets) {
    final allFields = SplayTreeSet<String>()
      ..addAll(
        targets
            .expand((t) => t.values)
            .expand((g) => g.values)
            .expand(_expandFieldsFor),
      );
    if (!allFields.add(AppMessageConstants.commandKey)) {
      throw const FormatException(
        'The field key "${AppMessageConstants.commandKey}" '
        'is reserved and must not be used',
      );
    }
    return allFields;
  }

  Set<String> _expandFieldsFor(AppMessage message) {
    final messageKeys = <String>{};
    _fieldsFor(message, messageKeys);
    return messageKeys;
  }

  void _fieldsFor(AppMessage message, Set<String> messageKeys) {
    for (final MapEntry(:key, :value) in message.entries) {
      if (value case AppMessageModelField(:final name)) {
        final model = models[name];
        if (model == null) {
          throw FormatException(
            'Cannot reference non existent model: $name',
            message,
          );
        }
        _fieldsFor(model, messageKeys);
      } else if (!messageKeys.add(key)) {
        throw FormatException('Duplicate key in AppMessage: $key', message);
      }
    }
  }

  AppMessageTargetGroups _collectTargetGroups() {
    final targetGroups = <String, AppMessageTargetPair>{};

    for (final MapEntry(key: groupName, value: message)
        in watchMessages.entries) {
      targetGroups
          .putIfAbsent(groupName, () => (app: {}, watch: {}))
          .watch
          .addAll(message);
    }

    for (final MapEntry(key: groupName, value: message)
        in appMessages.entries) {
      targetGroups
          .putIfAbsent(groupName, () => (app: {}, watch: {}))
          .app
          .addAll(message);
    }

    for (final MapEntry(key: groupName, value: group) in targetGroups.entries) {
      final overlap = group.watch.keys.toSet().intersection(
        group.app.keys.toSet(),
      );
      if (overlap.isNotEmpty) {
        throw FormatException(
          'Duplicate message keys in group $groupName '
          'across devices: ${overlap.join(', ')}',
        );
      }
    }

    return targetGroups;
  }
}

typedef AppMessageTarget = Map<String, AppMessageGroup>;

extension AppMessageTargetX on AppMessageTarget {
  int _maxPayloadSize(
    int defaultStringSize,
    Map<String, int> modelSizes, {
    bool addModel = false,
  }) => values
      .map(
        (g) => g._maxPayloadSize(
          defaultStringSize,
          modelSizes,
          addModel: addModel,
        ),
      )
      .fold(0, max);
}

typedef AppMessageGroup = Map<String, AppMessage>;

extension AppMessageGroupX on AppMessageGroup {
  int _maxPayloadSize(
    int defaultStringSize,
    Map<String, int> modelSizes, {
    bool addModel = false,
  }) {
    var maxSize = 0;
    for (final MapEntry(:key, :value) in entries) {
      final modelSize = value._maxPayloadSize(defaultStringSize, modelSizes);
      if (addModel) {
        modelSizes[key] = modelSize;
      }
      maxSize = max(maxSize, modelSize);
    }
    return maxSize;
  }
}

typedef AppMessage = Map<String, AppMessageField>;

extension AppMessageX on AppMessage {
  int _maxPayloadSize(int defaultStringSize, Map<String, int> modelSizes) =>
      values
          .map((field) => field.maxPayloadSize(defaultStringSize, modelSizes))
          .fold(1 /* for the COMMAND */, (a, b) => a + b);
}

typedef AppMessageTargetPair = ({AppMessageGroup app, AppMessageGroup watch});

extension AppMessageTargetPairX on AppMessageTargetPair {
  AppMessageGroup get all => {...app, ...watch};
}

typedef AppMessageTargetGroups = Map<String, AppMessageTargetPair>;
