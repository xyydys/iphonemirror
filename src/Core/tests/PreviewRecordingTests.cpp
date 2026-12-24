#include "Renderer/PreviewRecording.h"

#include <array>
#include <cstdio>
using iPhoneMirror::renderer::PreviewRecording;

int main() {
    const std::array<unsigned char, 12> padded{10,20,0,0,30,40,0,0,128,129,0,0};
    std::array<unsigned char, 6> data{};
    std::uint64_t expected{};
    std::int64_t time{};
    PreviewRecording output(2,2);
    const auto now = std::chrono::steady_clock::now();
    if (output.needs_refresh(now)) return 14;
    if (output.reserve() || !output.arm(1000) || output.arm(999)) return 1;
    if (!output.needs_refresh(now)) return 15;
    if (!output.reserve() || output.accept(1200,false)) return 2;
    if (output.read(data.data(),data.size(),time,expected,0) != 0 || expected != 0) return 3;
    if (!output.reserve() || !output.accept(1300,true) || !output.reserve()) return 4;
    const auto presented = std::chrono::steady_clock::now();
    if (output.needs_refresh(presented) ||
        !output.needs_refresh(presented + std::chrono::seconds(6))) return 16;
    output.stop(1450);
    if (output.needs_refresh(presented + std::chrono::seconds(6))) return 17;
    if (output.reserve() || !output.accept(1395,true) ||
        output.read(data.data(),data.size(),time,expected,0)!=0 || expected!=2) return 5;
    output.publish(padded.data(),4,1300,false);
    output.publish(padded.data(),4,1395,true);
    if (output.read(data.data(),data.size(),time,expected,0)!=1 || time!=1300 || expected!=2 ||
        data[2]!=30 || data[5]!=129) return 6;
    if (output.read(data.data(),data.size(),time,expected,0)!=2 || time!=1395 || expected!=2 ||
        output.read(data.data(),data.size(),time,expected,0)!=3 || time!=1450) return 7;
    PreviewRecording canceled(2,2);
    if (!canceled.arm(1000) || !canceled.reserve()) return 8;
    canceled.stop(1200);
    if (canceled.accept(1201,true) ||
        canceled.read(data.data(),data.size(),time,expected,0)!=3 || expected!=0) return 9;
    PreviewRecording overflow(2,2);
    if (!overflow.arm(1000)) return 10;
    for (int i=0;i<161;++i) {
        if (!overflow.reserve() || !overflow.accept(1100+i,true)) return 11;
        overflow.publish(padded.data(),4,1100+i,false);
    }
    if (overflow.read(data.data(),data.size(),time,expected,0)!=PreviewRecording::Overloaded ||
        expected!=161 || overflow.reserve()) return 12;
    PreviewRecording invalid(2,2);
    if (!invalid.arm(1000) || !invalid.reserve() || invalid.accept(999,true) ||
        invalid.read(data.data(),data.size(),time,expected,0)!=PreviewRecording::BadTimestamp) return 13;
    // Stop samples its clock on the caller thread. Present can win the
    // queue mutex before that cutoff arrives. Its accepted frame must drain.
    PreviewRecording racing(2,2);
    if (!racing.arm(1000) || !racing.reserve() || !racing.accept(1301,true)) return 18;
    racing.stop(1300);
    if (racing.reserve() || racing.read(data.data(),data.size(),time,expected,0)!=0 || expected!=1)
        return 19;
    racing.publish(padded.data(),4,1301,true);
    if (racing.read(data.data(),data.size(),time,expected,0)!=PreviewRecording::Generated ||
        time!=1301 || expected!=1 || racing.read(data.data(),data.size(),time,expected,0)!=PreviewRecording::Done ||
        time<1301 || expected!=1) return 20;
    if (!PreviewRecording::valid_size(1326,2880) || !PreviewRecording::valid_size(2160,3840) ||
        !PreviewRecording::valid_size(3840,2160) || PreviewRecording::valid_size(3840,2162) ||
        PreviewRecording::valid_size(1326,3842) || PreviewRecording::valid_size(3842,1080) ||
        PreviewRecording::valid_size(1327,2880) || PreviewRecording::valid_size(0,2)) return 21;
    // A native portrait frame keeps every row through a padded readback.
    PreviewRecording portrait(1326,2880);
    const unsigned pitch = 1408, rows = 2880*3/2;
    std::vector<unsigned char> source(std::size_t(pitch)*rows, 0xEE), frame(portrait.bytes);
    for (unsigned y=0;y<rows;++y)
        for (unsigned x=0;x<1326;++x) source[std::size_t(y)*pitch+x] = static_cast<unsigned char>((x+y*7)%200);
    if (!portrait.arm(1000) || !portrait.reserve() || !portrait.accept(1100,true)) return 22;
    portrait.publish(source.data(),pitch,1100,false);
    if (portrait.read(frame.data(),portrait.bytes,time,expected,0)!=PreviewRecording::Original) return 23;
    for (unsigned y=0;y<rows;++y)
        for (unsigned x=0;x<1326;++x)
            if (frame[std::size_t(y)*1326+x] != (x+y*7)%200) return 24;
    std::puts("Preview recording: per-Present events, row pitch, no-loss drain, cutoff, overflow and time ordering passed.");
}
