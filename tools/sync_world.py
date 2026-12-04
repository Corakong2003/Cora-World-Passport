"""Set the local Cora device clock via USB. Requires pyserial."""
import argparse, re, time
import serial

def sync(port):
    with serial.Serial(port,115200,timeout=.25,write_timeout=2) as dev:
        deadline=time.monotonic()+18
        sent=0
        ready=ack=False
        while time.monotonic()<deadline:
            if time.monotonic()>=sent:
                cmd='CORA?' if not ready or ack else 'TIME '+str(int(time.time()))
                dev.write(('\n'+cmd+'\n').encode())
                sent=time.monotonic()+1
            msg=dev.readline().decode('utf8','replace')
            if any(x in msg for x in ['Guru Meditation','abort()','panic\'ed','Stack canary','stack overflow']):
                raise RuntimeError('Device reported a runtime fault')
            if 'CORA:' not in msg: continue
            print(msg.strip(),flush=True)
            if 'CLOCK OK Beijing' in msg: ack=True
            m=re.search(r'WORLD 1 ready minute=(-?\d+) phase=(\d+)',msg)
            if m:
                ready=True
                minute=(int(time.time())//60+480)%1440
                phase=2 if minute<540 or minute>=1320 else int(minute>=1080)
                if ack and int(m[1])==minute and int(m[2])==phase:
                    print('Beijing clock and phase verified')
                    return
        raise RuntimeError('No confirmed time sync')
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('port')
    sync(parser.parse_args().port)
