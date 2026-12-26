#!/usr/bin/env python3
"""Host-only tests of passive diagnostics and local display admission.
No emulator, input action, music, socket connection or legal choice."""
import importlib.util
import os
import stat
import sys
import unittest
from pathlib import Path
from unittest.mock import patch
from types import SimpleNamespace

name=sys.argv.pop(1)
spec=importlib.util.spec_from_file_location("interactive_runner_under_test",name)
runner=importlib.util.module_from_spec(spec)
spec.loader.exec_module(runner)
class Probe:
    def __init__(self,seq): self.seq=seq;self.reads=[]
    def words(self,addr,n,virtual=False):
        self.reads.append((addr,n,virtual));return [self.seq]
class Test(unittest.TestCase):
    def test_absent_and_stale_display(self):
        for env in ({},{'DISPLAY':':8873'}, {'DISPLAY':'remote.example:0'},
                    {'WAYLAND_DISPLAY':'wayland-missing'}, {'XDG_RUNTIME_DIR':'/not/a/real/dir','WAYLAND_DISPLAY':'wayland-0'}):
            with self.assertRaisesRegex(ValueError,'real local'):runner.interactive_environment(env)
    def test_real_local_socket_admission_contract(self):
        # Mock only the file-type metadata in host test, not native input.
        with patch.object(Path,'stat',return_value=SimpleNamespace(st_mode=stat.S_IFSOCK)):
            for env in ({'DISPLAY':':0'}, {'WAYLAND_DISPLAY':'wayland-0','XDG_RUNTIME_DIR':'/local/session'}):
                self.assertEqual(runner.interactive_environment(env),env)
                for driver in ('offscreen','dummy','headless'):
                    with self.assertRaisesRegex(ValueError,'refuses'):runner.interactive_environment(dict(env,SDL_VIDEODRIVER=driver))
            with self.assertRaisesRegex(ValueError,'real local'):runner.interactive_environment({'DISPLAY':'other-host:0'})
        with patch.object(Path,'stat',return_value=SimpleNamespace(st_mode=stat.S_IFREG)):
            with self.assertRaisesRegex(ValueError,'real local'):runner.interactive_environment({'DISPLAY':':0'})
    def test_live_observation_bracket(self):
        addr=4096
        r=[0]*608
        probe=Probe(2)
        with self.assertRaisesRegex(ValueError,'not the selected'):runner.interactive_snapshot(probe,addr,r)
        self.assertFalse(probe.reads)
        r[585]=0x4c494631
        for seq in (0,1,3):
            r[584]=seq
            self.assertIsNone(runner.interactive_snapshot(probe,addr,r))
        self.assertFalse(probe.reads)
        r[584]=2
        self.assertIsNone(runner.interactive_snapshot(Probe(4),addr,r))
        r[586:608]=range(22)
        result=runner.interactive_snapshot(probe,addr,r)
        self.assertEqual(probe.reads,[(addr+584*4,1,True)])
        self.assertIs(result['observed_nonterminal'],True)
        self.assertEqual(result['sequence'],2)
        self.assertEqual(result['source_snapshot_valid'],1)
        self.assertEqual(result['actual_xid_attached_mask'],10)
        self.assertEqual(result['first_title_landmark'],18)
        self.assertNotIn('LOAD',result)
if __name__=='__main__':unittest.main()
