/*
  ==============================================================================

    TicketMaster.h
    Created: 5 Oct 2026 12:15:54pm
    Author:  ajmul

  ==============================================================================
*/
 
//#pragma once
//class DemoClass : public DynamicObject
//{
//public:
//    DemoClass(Component& ownerComponent) : owner(ownerComponent) {}
//
//    // Static method that JavaScript will call
//    static var print(const var::NativeFunctionArgs& args)
//    {
//        if (args.numArguments > 0)
//        {
//            // Retrieve the owner from the dynamic object instance
//            if (auto* thisObject = dynamic_cast<DemoClass*>(args.thisObject.getObject()))
//            {
//                // Call a native method to handle the output
//                thisObject->owner.consoleOutput(args.arguments[0].toString());
//            }
//        }
//        return var::undefined();
//    }
//
//private:
//    Component& owner;
//    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DemoClass)
//};
#pragma once
#include <JuceHeader.h>

void getTicketmasterEvent();
void ParseJSON();
