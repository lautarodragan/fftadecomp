/* 0x081023E8 - 1,888 bytes (1,886 of code and literals, 2 of trailing
 * alignment). RemainingBand43_001023E8: the event script of a two-stage
 * model motion (a model rises from the source actor, swings out towards
 * the target and back, then waits for the record's mode before it is
 * destroyed). One call per frame; `event->phase` selects the step.
 *
 * Notes on the original's code shape (see patterns.md):
 * - Point is an 8-byte, word-aligned struct (agbcc's 32-bit structure size
 *   boundary), i.e. DImode, so `first`/`last` live in registers until their
 *   address is taken and their halfword stores become and/orr merges with
 *   the 0xFFFF0000 and 0xFFFF masks; `from` is written through a pointer and
 *   keeps strh.
 * - The first motion is started by an inline helper: its parameters are
 *   evaluated before the `first.z` merge creates the &first address copy,
 *   which gives GCSE's PRE copies the original's order (&main, bufferA,
 *   &first, bufferB, &from, &last).
 * - The offset table is copied through a walking pointer (12 + 4 bytes: the
 *   original's ldmia/stmia, then `ldr r0, [r0]` from the advanced pointer
 *   and `str [sp, #36]`).
 * - `buffer_c`/`buffer_d` are declared after `orientation` is read: both are
 *   evicted from their registers by reload and get stack slots in pseudo
 *   order, so the orientation index must be numbered first. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
	u16 x, y, z;
} Point;

typedef union {
	u8 bytes[12];
	u16 value;
} Tween;

typedef struct {
	u16 x, z;
} Offset;

typedef struct {
	u32 words[3];
} OffsetCopyPrefix;

typedef union {
	Offset values[4];
	struct {
		OffsetCopyPrefix first;
		u32 tail;
	} copy;
} OffsetTable;

typedef struct {
	u16 phase, pad;
	void *record;
	u8 *shared;
	u8 reserved[8];
	u16 mode;
} Event;

typedef struct {
	u8 reserved0[4];
	u16 counter;
	u8 mode, signal;
	u8 *shared;
	s8 orientation;
	u8 timing, pad14[2];
	void *main, *children[4];
	u8 bufferA[120], bufferB[120], bufferC[120], bufferD[120];
	u8 flag, bindings[4], pad521[3];
	Point source, target;
	void *motionA, *motionB, *actor, *intro, *record, *signalTask, *effect;
	Tween a, b, c;
} Work;

extern const OffsetTable Offsets;
extern u8 InitialBindings[];
extern u8 ReturnBindings[];
extern const u8 data_0839EF98[];
extern const u8 data_0839EFB4[];
extern const u8 data_0839EFB0[];

extern void *Intro(void *, const void *, int, int, int, void *);
extern void *PollIntro(void *);
extern void *Nested(void *);
extern void Source(void *, u16 *, u16 *, u16 *);
extern void Destination(void *, u16 *, u16 *, u16 *);
extern u32 Orientation(void *);
extern void *CreateModels(u32, const Point *, void **);
extern u32 Root(u32);
extern s32 Divide(s32, s32);
extern void *Motion(void **, const void *, const void *, int, int, void *, void *, void *, int, void *);
extern u8 Started(void *);
extern void Attach(void *, void **, int);
extern void ActorMode(void *, int);
extern void Stop(void *);
extern void SetSpriteVisible(void *, int);
extern void *Aux(const void *, int, int, int, void *);
extern void UpdateModels(Work *);
extern u8 Complete(void *);
extern void SetSpritePaused(void *, int);
extern void *Tick(void *);
extern void *Begin(void *, void **, u32, int, u8 *, const void *, int, u32, void *);
extern void InitTween(Tween *, int, int, int);
extern void Step(Tween *);
extern u8 Done(Tween *);
extern void GetSpritePosition(void *, s16 *, s16 *, s16 *);
extern void Position(void *, int, int, int);
extern void SetSpriteScale(void *, int, int, int);
extern void SetSpriteAffine(void *, int);
extern void *RecordPart(void *, int);
extern void UpdateRecord(void *, int);
extern u8 RecordMode(void *, int);
extern void RemoveSprite(void *);
extern void DestroyChildren(void **, int);

/* The first motion rises from 56 above the source to 48 frames later. */
static inline void *StartFirstMotion(void **main, void *buffer, const Point *source, void *node)
{
	Point first;

	first.x = source->x;
	first.y = source->y + 56;
	first.z = source->z;
	return Motion(main, &first, &first, 64, 48, 0, buffer, 0, 1, node);
}

u32 RemainingBand43_001023E8(void *node, Event *event, Work *work)
{
	switch (event->phase) {
	case 0:
		work->record = event->record;
		work->shared = event->shared;
		work->mode = event->mode;
		work->intro = Intro(work->record, data_0839EF98, 2, 7, 0, node);
		work->actor = Nested(work->record);
		Source(work->actor, &work->source.x, &work->source.y, &work->source.z);
		work->orientation = Orientation(work->actor);
		Destination(work->record, &work->target.x, &work->target.y, &work->target.z);
		*work->shared = 0;
		break;

	case 256: {
		/* Wait for the intro, then create the models and start both
		 * motions; the second one's duration grows with the distance. */
		void *intro = PollIntro(work->intro);

		work->intro = intro;
		if (!intro) {
			Point last, from;
			OffsetTable offsets;
			u8 i;
			s16 dx, dy, dz;
			u32 flat, dist, sum;
			u8 duration;
			const Point *source, *target;
			u32 timing;
			void *buffer_b;

			work->main = CreateModels(work->mode, &work->source, work->children);
			work->flag = 0;
			for (i = 0; i < 4; ++i)
				work->bindings[i] = -InitialBindings[i];

			source = &work->source;
			target = &work->target;
			dx = target->x - source->x;
			dy = target->y - source->y;
			dz = target->z - source->z;
			/* One `sum` variable for both radicands, shifted in its own
			 * statement (the original's sum in r1, copied to r0). */
			sum = dx * dx + dz * dz;
			sum <<= 8;
			flat = (u16)Root(sum) >> 4;
			sum = flat * flat;
			sum += dy * dy;
			sum <<= 8;
			dist = (u16)Root(sum) >> 4;
			duration = Divide(dist, 5);
			duration += 12;
			if (duration <= 2)
				duration = 3;
			if (duration > 59)
				duration = 59;
			work->timing = duration;

			work->motionA = StartFirstMotion(&work->main, work->bufferA, source, node);

			timing = work->timing;
			{
				u8 orientation = work->orientation;
				void *buffer_c, *buffer_d;
				Point *p;

				buffer_b = work->bufferB;
				p = &from;
				buffer_c = work->bufferC;
				buffer_d = work->bufferD;
				{
					const OffsetCopyPrefix *t = &Offsets.copy.first;

					offsets.copy.first = *t++;
					offsets.copy.tail = *(const u32 *)t;
				}
				p->x = source->x + offsets.values[orientation].x;
				p->y = source->y + 48;
				p->z = source->z + offsets.values[orientation].z;

				last.x = target->x;
				last.y = target->y + 24;
				last.z = target->z;
				work->motionB = Motion(&work->main, &from, &last, 48, timing,
				                       buffer_b, buffer_c, buffer_d, 0, node);
			}
			++event->phase;
		}
		break;
	}

	case 257:
		if (Started(work->motionA) && Started(work->motionB)) {
			u8 i;

			for (i = 0; i < 4; ++i)
				Attach(work->motionA, &work->children[i], InitialBindings[i]);
			ActorMode(work->actor, 140);
			work->counter = 16;
			++event->phase;
		}
		break;

	case 258:
		if (!--work->counter) {
			Stop(work->motionA);
			SetSpriteVisible(work->main, 1);
			work->effect = Aux(data_0839EFB4, 2, 4, 0, node);
			++event->phase;
		}
		break;

	case 259:
		UpdateModels(work);
		if (Complete(work->motionA)) {
			SetSpritePaused(work->main, 1);
			++event->phase;
		}
		break;

	case 260: {
		void *motion;

		UpdateModels(work);
		motion = Tick(work->motionA);
		work->motionA = motion;
		if (!motion) {
			work->signalTask = Begin(work->record, 0, 152, 1, &work->signal,
			                         data_0839EFB0, 0, 0, node);
			InitTween(&work->a, 0, 16, 12);
			InitTween(&work->b, (s16)(work->source.y + 56), (s16)(work->source.y + 44), 12);
			InitTween(&work->c, 0, 16, 12);
			++event->phase;
		}
		break;
	}

	case 261: {
		/* Swing out: step the three tweens and pose the model. */
		s16 x, y, z;
		u8 angle;

		Step(&work->a);
		Step(&work->b);
		Step(&work->c);
		GetSpritePosition(work->main, &x, &y, &z);
		switch (work->orientation) {
		case 0: z = work->source.z - work->a.value; break;
		case 1: x = work->source.x + work->a.value; break;
		case 2: z = work->source.z + work->a.value; break;
		case 3: x = work->source.x - work->a.value; break;
		}
		y = work->b.value;
		Position(work->main, x, y, z);
		angle = work->c.bytes[0];
		if (work->orientation <= 1)
			angle = ~angle + 1;
		SetSpriteScale(work->main, 256, 256, angle << 8);
		if (Done(&work->a)) {
			InitTween(&work->a, 16, 0, 12);
			InitTween(&work->b, (s16)(work->source.y + 44), (s16)(work->source.y + 56), 12);
			InitTween(&work->c, 16, 0, 12);
			work->counter = 12;
			++event->phase;
		}
		break;
	}

	case 262:
		/* Swing back after a 12-frame pause, until the signal arrives. */
		if (!Done(&work->a)) {
			s16 x, y, z;
			u8 angle;

			if (work->counter && --work->counter)
				break;
			y = work->b.value;
			Step(&work->a);
			Step(&work->b);
			Step(&work->c);
			GetSpritePosition(work->main, &x, &y, &z);
			switch (work->orientation) {
			case 0: z = work->source.z - work->a.value; break;
			case 1: x = work->source.x + work->a.value; break;
			case 2: z = work->source.z + work->a.value; break;
			case 3: x = work->source.x - work->a.value; break;
			}
			y = work->b.value;
			Position(work->main, x, y, z);
			angle = work->c.bytes[0];
			if (work->orientation <= 1)
				angle = ~angle + 1;
			SetSpriteScale(work->main, 256, 256, angle << 8);
		}
		if (work->signal) {
			u8 i;

			for (i = 0; i < 4; ++i)
				Attach(work->motionB, &work->children[i], ReturnBindings[i]);
			SetSpritePaused(work->main, 0);
			SetSpriteAffine(work->main, 0);
			Stop(work->motionB);
			UpdateRecord(RecordPart(work->record, 0), 0);
			++event->phase;
		}
		break;

	case 263:
		if (Complete(work->motionB)) {
			if (!RecordMode(work->record, 0))
				*work->shared = 2;
			else
				*work->shared = 1;
			++event->phase;
		}
		break;

	case 264: {
		void *motion = Tick(work->motionB);

		work->motionB = motion;
		if (!motion) {
			RemoveSprite(work->main);
			work->main = motion;
			DestroyChildren(work->children, 4);
			event->phase = 2;
		}
		break;
	}
	}
	return 0;
}
