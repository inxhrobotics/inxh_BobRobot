/*
  INXH Robotics Bob Kit - Blockly C++ Code Generators
  Transforms visual blocks into clean C++ code using BobRobot.h
*/

Blockly.Arduino['bob_home'] = function(block) {
  Blockly.Arduino.definitions_['define_bob'] = '#include <BobRobot.h>\nBobRobot bob;';
  Blockly.Arduino.setups_['setup_bob'] = 'bob.init();';
  return 'bob.home();\n';
};

Blockly.Arduino['bob_walk'] = function(block) {
  Blockly.Arduino.definitions_['define_bob'] = '#include <BobRobot.h>\nBobRobot bob;';
  Blockly.Arduino.setups_['setup_bob'] = 'bob.init();';
  var direction = block.getFieldValue('DIRECTION');
  var steps = block.getFieldValue('STEPS');
  if (direction === 'FORWARD') {
    return 'bob.walkForward(' + steps + ');\n';
  } else {
    return 'bob.walkBackward(' + steps + ');\n';
  }
};

Blockly.Arduino['bob_turn'] = function(block) {
  Blockly.Arduino.definitions_['define_bob'] = '#include <BobRobot.h>\nBobRobot bob;';
  Blockly.Arduino.setups_['setup_bob'] = 'bob.init();';
  var direction = block.getFieldValue('DIRECTION');
  var steps = block.getFieldValue('STEPS');
  if (direction === 'LEFT') {
    return 'bob.turnLeft(' + steps + ');\n';
  } else {
    return 'bob.turnRight(' + steps + ');\n';
  }
};

Blockly.Arduino['bob_dance'] = function(block) {
  Blockly.Arduino.definitions_['define_bob'] = '#include <BobRobot.h>\nBobRobot bob;';
  Blockly.Arduino.setups_['setup_bob'] = 'bob.init();';
  var move = block.getFieldValue('MOVE');
  if (move === 'DANCE') return 'bob.dance();\n';
  if (move === 'MOONWALK') return 'bob.moonwalk(3);\n';
  if (move === 'TIPTOE') return 'bob.tiptoe(3);\n';
  return 'bob.shakeLeg(3);\n';
};

Blockly.Arduino['bob_show_expression'] = function(block) {
  Blockly.Arduino.definitions_['define_bob'] = '#include <BobRobot.h>\nBobRobot bob;';
  Blockly.Arduino.setups_['setup_bob'] = 'bob.init();';
  var expression = block.getFieldValue('EXPRESSION');
  return 'bob.showExpression(' + expression + ');\n';
};

Blockly.Arduino['bob_play_sound'] = function(block) {
  Blockly.Arduino.definitions_['define_bob'] = '#include <BobRobot.h>\nBobRobot bob;';
  Blockly.Arduino.setups_['setup_bob'] = 'bob.init();';
  var sound = block.getFieldValue('SOUND');
  return 'bob.playSound(' + sound + ');\n';
};

Blockly.Arduino['bob_read_touch'] = function(block) {
  Blockly.Arduino.definitions_['define_bob'] = '#include <BobRobot.h>\nBobRobot bob;';
  Blockly.Arduino.setups_['setup_bob'] = 'bob.init();';
  return ['bob.readTouch()', Blockly.Arduino.ORDER_ATOMIC];
};

Blockly.Arduino['bob_read_tilt'] = function(block) {
  Blockly.Arduino.definitions_['define_bob'] = '#include <BobRobot.h>\nBobRobot bob;';
  Blockly.Arduino.setups_['setup_bob'] = 'bob.init();';
  return ['bob.readTilt()', Blockly.Arduino.ORDER_ATOMIC];
};

Blockly.Arduino['bob_read_sonar'] = function(block) {
  Blockly.Arduino.definitions_['define_bob'] = '#include <BobRobot.h>\nBobRobot bob;';
  Blockly.Arduino.setups_['setup_bob'] = 'bob.init();';
  return ['bob.getDistanceCM()', Blockly.Arduino.ORDER_ATOMIC];
};
