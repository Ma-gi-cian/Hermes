#include <hermes/hermes.h>
#include <iostream>
#include <jsi/jsi.h>

using namespace facebook;

int main() {
  // make The runtime
  auto runtime = facebook::hermes::makeHermesRuntime();

  // Registering a native javascript function
  auto myLog = jsi::Function::createFromHostFunction(
      *runtime, jsi::PropNameID::forAscii(*runtime, "myLogFunc"),
      1, // param count
      [](jsi::Runtime &rt, const jsi::Value &thisVal, const jsi::Value *args,
         size_t count) -> jsi::Value {
        if (count > 0) {
          std::cout << "[JS Log]: " << args[0].toString(rt).utf8(rt)
                    << std::endl;
        }
        return jsi::Value::undefined();
      });
  /*
  The runtime->global() returns the globalThis - that is it's name in the
  console window
  when we do console.log - it is pull from the globalThis. Try doing 
  console.log alongside globalThis.console.log - will be the same
  */ 
  runtime->global().setProperty(*runtime, "myLogFunc", myLog);

  // Execute the javascript - need to check which one handles the aot exectuion
  runtime->evaluateJavaScript(
      std::make_unique<jsi::StringBuffer>("myLogFunc('This is Aditya Jha');"),
      "main.js");

  return 0;
}
