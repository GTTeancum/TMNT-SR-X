# Original shared Character AddComponent/RemoveComponent lifecycle
Game.exe #5366/#5367, Component #1182/#1183/#1196/#1197. Actual retained list Add precedes owner setter and genuine virtual OnAdd; null Add reaches list before failed callvirt. Remove nullable early return, actual OnRemove before list Remove and owner=null even if list returns false. Canonical same shared Animator/object/source visit IDs from R177. Source literal return event bodies and actual owner field providers; abstract host source only, no live actor/list mutation or native/held.

Shared base Component #1186/#1187/#1188 actual literal Init/Uninit/Reset bodies now included; original Add/Remove fixture32 regression.
